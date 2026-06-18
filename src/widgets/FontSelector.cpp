#include "FontSelector.h"

#include <QPushButton>
#include <QFrame>
#include <QTabWidget>
#include <QListWidget>
#include <QAbstractItemView>
#include <QVBoxLayout>
#include <QFontDatabase>
#include <QSettings>
#include <QSet>
#include <QHash>
#include <QMap>
#include <QPair>
#include <QPoint>
#include <QStringList>
#include <algorithm>

namespace {
// A readable point size for the in-font preview rows.
constexpr int kPreviewPointSize = 12;

// Trailing tokens treated as "style words" when splitting a family name into a
// base prefix + a style suffix (case-insensitive). Covers weights, widths, slope,
// the standalone modifiers that precede them ("semi"/"demi"/"extra"/"ultra"), and
// common ABBREVIATIONS (Cond, SemBd, ExtB, Blk, Obl, ...), so suffixes like
// "Semi Bold" / "Demi Cond" / "SemBd" peel fully. Used by the style-word FALLBACK
// for typefaces whose plain base family is not itself installed; the primary
// grouping is by shared base-family prefix (see groupBaseOf()).
const QSet<QString>& styleWords() {
    static const QSet<QString> words = {
        "thin", "hairline", "extralight", "ultralight", "semilight", "light",
        "regular", "normal", "book", "medium", "semibold", "demibold", "semi", "demi",
        "extra", "ultra",
        "bold", "extrabold", "ultrabold", "black", "heavy", "extrablack", "ultrablack",
        "italic", "oblique",
        "condensed", "semicondensed", "extracondensed", "ultracondensed", "narrow",
        "expanded", "extended", "wide", "semiexpanded",
        // abbreviations (3+ chars only -- 2-letter abbreviations risk folding
        // unrelated families together in the fallback path)
        "cond", "comp", "compressed", "extd", "extb", "extg", "semibd", "sembd",
        "smbd", "demibd", "blk", "obl", "ital", "reg"
    };
    return words;
}

// Split a family name into (prefix, styleSuffix) by peeling trailing style words.
// "Arial"            -> ("Arial", "")
// "Arial Black"      -> ("Arial", "Black")
// "Segoe UI Semibold"-> ("Segoe UI", "Semibold")
// "Roboto Condensed Italic" -> ("Roboto", "Condensed Italic")
// At least one leading token is always kept as the prefix.
QPair<QString, QString> splitFamily(const QString& name) {
    const QStringList toks = name.split(' ', Qt::SkipEmptyParts);
    int end = toks.size();
    while (end > 1 && styleWords().contains(toks[end - 1].toLower())) {
        --end;
    }
    const QString prefix = QStringList(toks.mid(0, end)).join(' ');
    const QString suffix = QStringList(toks.mid(end)).join(' ');
    return { prefix, suffix };
}

// True for the "default" style parts that should render as plain Regular.
bool isRegularPart(const QString& s) {
    return s.isEmpty() || s.compare("regular", Qt::CaseInsensitive) == 0
                       || s.compare("normal", Qt::CaseInsensitive) == 0;
}

// Combine a family-name suffix (e.g. "Light") with a within-family style (e.g.
// "Italic") into a single user-facing label: "Light Italic". "Regular"/"Normal"
// parts are dropped, and repeated words are de-duplicated so a sibling family whose
// own reported style echoes its name suffix (e.g. "Roboto Bold" reporting style
// "Bold") yields "Bold", not "Bold Bold". If nothing is left, the label is "Regular".
QString makeStyleLabel(const QString& suffix, const QString& withinStyle) {
    QStringList tokens;
    auto addTokens = [&tokens](const QString& s) {
        for (const QString& t : s.split(' ', Qt::SkipEmptyParts)) {
            if (isRegularPart(t)) {
                continue;
            }
            bool dup = false;
            for (const QString& existing : tokens) {
                if (existing.compare(t, Qt::CaseInsensitive) == 0) { dup = true; break; }
            }
            if (!dup) {
                tokens.append(t);
            }
        }
    };
    addTokens(suffix);
    addTokens(withinStyle);
    return tokens.isEmpty() ? QStringLiteral("Regular") : tokens.join(' ');
}

// The base family a given family folds into. PRIMARY rule: the shortest INSTALLED
// family that is a word-prefix of `family` (split on a space or a hyphen) -- so
// "Sitka Banner Semibold" -> "Sitka", "SimSun-ExtB" -> "SimSun", "Segoe UI Black"
// and "Segoe UI Variable Display" -> "Segoe UI", "Standard-trial 100" ->
// "Standard-trial". FALLBACK (no shorter installed prefix): strip trailing style
// words, so weight siblings still group even when the plain base isn't installed
// ("Acme Cond"/"Acme Light" with no plain "Acme" -> "Acme").
QString groupBaseOf(const QString& family, const QSet<QString>& familySet) {
    for (int i = 1; i < family.size(); ++i) {
        const QChar c = family.at(i);
        if (c == ' ' || c == '-') {
            const QString candidate = family.left(i);
            if (familySet.contains(candidate)) {
                return candidate;   // first (= shortest) installed word-prefix wins
            }
        }
    }
    return splitFamily(family).first;
}

// The variant suffix of `family` relative to its base: the part after the base and
// its separator. "Sitka Banner" / "Sitka" -> "Banner"; "SimSun-ExtB" / "SimSun" ->
// "ExtB"; base itself -> "".
QString suffixAfterBase(const QString& family, const QString& base) {
    if (family == base) {
        return QString();
    }
    if (family.startsWith(base)) {
        QString rest = family.mid(base.size());
        int i = 0;
        while (i < rest.size() && (rest.at(i) == ' ' || rest.at(i) == '-')) {
            ++i;
        }
        return rest.mid(i);
    }
    return splitFamily(family).second;   // base reached via the style-word fallback
}

// The cached family grouping (built once from FontSelector::allFamilies()).
struct Grouping {
    QMap<QString, QStringList> members;    // base -> member families (only real groups)
    QHash<QString, QString> familyToBase;  // member family -> base (grouped families only)
    QStringList display;                   // grouped bases + ungrouped families, sorted unique
};

Grouping buildGrouping(const QStringList& families) {
    const QSet<QString> familySet(families.begin(), families.end());

    // Bucket families by the base they fold into.
    QMap<QString, QStringList> byBase;
    for (const QString& f : families) {
        byBase[groupBaseOf(f, familySet)].append(f);
    }

    Grouping g;
    for (auto it = byBase.constBegin(); it != byBase.constEnd(); ++it) {
        const QString& base = it.key();
        const QStringList& fams = it.value();
        if (fams.size() >= 2) {
            // Two+ families fold into this base -> show one grouped entry.
            g.members.insert(base, fams);
            for (const QString& f : fams) {
                g.familyToBase.insert(f, base);
            }
            g.display.append(base);
        } else {
            g.display.append(fams);   // singleton: shown as its own family
        }
    }
    g.display.removeDuplicates();
    g.display.sort(Qt::CaseInsensitive);
    return g;
}

const Grouping& grouping() {
    static const Grouping g = buildGrouping(FontSelector::allFamilies());
    return g;
}

// Strip a Windows font registry value name down to a candidate family name:
//   "Arial (TrueType)"            -> "Arial"
//   "Cambria & Cambria Math ..."  -> "Cambria", "Cambria Math"
// Returns the trimmed pieces (split on '&'); the trailing " (TrueType)/(OpenType)"
// type tag is removed first.
QStringList candidateFamiliesFromRegName(const QString& regName) {
    QString s = regName;
    const int tagIdx = s.lastIndexOf(" (");
    if (tagIdx >= 0) {
        s = s.left(tagIdx);
    }
    QStringList pieces;
    for (const QString& part : s.split('&', Qt::SkipEmptyParts)) {
        const QString trimmed = part.trimmed();
        if (!trimmed.isEmpty()) {
            pieces.append(trimmed);
        }
    }
    return pieces;
}
} // namespace

FontSelector::FontSelector(QWidget* parent)
    : QWidget(parent)
    , m_button(new QPushButton(this))
    , m_popup(nullptr)
    , m_tabs(nullptr)
    , m_allList(nullptr)
    , m_userList(nullptr)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_button->setText("Select font ▾");
    // Left-align the label so it reads like a combo box.
    m_button->setStyleSheet("text-align: left; padding: 4px 8px;");
    layout->addWidget(m_button);

    connect(m_button, &QPushButton::clicked, this, &FontSelector::togglePopup);
}

QFont FontSelector::currentFont() const {
    return QFont(m_family);
}

void FontSelector::setCurrentFont(const QFont& font) {
    // Show the grouped base for the actual family (e.g. "Roboto Light" -> "Roboto").
    selectFamily(displayBaseOf(font.family()), /*emitSignal=*/false);
}

const QStringList& FontSelector::allFamilies() {
    // Computed once; QStringList copy-on-write makes returning a reference cheap.
    static const QStringList families = QFontDatabase::families();
    return families;
}

const QStringList& FontSelector::displayFamilies() {
    return grouping().display;
}

QString FontSelector::displayBaseOf(const QString& family) {
    const auto it = grouping().familyToBase.constFind(family);
    return it != grouping().familyToBase.constEnd() ? it.value() : family;
}

QList<FontStyleOption> FontSelector::styleOptionsFor(const QString& displayBase) {
    QList<FontStyleOption> options;
    QSet<QString> seenLabels;

    auto addStylesOf = [&](const QString& family, const QString& suffix) {
        const QStringList styles = QFontDatabase::styles(family);
        if (styles.isEmpty()) {
            // Family with no reported styles -> a single default entry.
            const QString label = makeStyleLabel(suffix, QString());
            if (!seenLabels.contains(label)) {
                seenLabels.insert(label);
                options.append({ label, family, QString() });
            }
            return;
        }
        for (const QString& st : styles) {
            const QString label = makeStyleLabel(suffix, st);
            if (!seenLabels.contains(label)) {
                seenLabels.insert(label);
                options.append({ label, family, st });
            }
        }
    };

    const auto it = grouping().members.constFind(displayBase);
    if (it != grouping().members.constEnd()) {
        // Grouped base: order members with the base (empty suffix) first, then the
        // rest alphabetically by suffix, and expand each member's styles.
        QStringList members = it.value();
        std::sort(members.begin(), members.end(), [&displayBase](const QString& a, const QString& b) {
            const QString sa = suffixAfterBase(a, displayBase);
            const QString sb = suffixAfterBase(b, displayBase);
            if (sa.isEmpty() != sb.isEmpty()) return sa.isEmpty();   // empty suffix first
            return sa.compare(sb, Qt::CaseInsensitive) < 0;
        });
        for (const QString& m : members) {
            addStylesOf(m, suffixAfterBase(m, displayBase));
        }
    } else {
        // Ungrouped family (or unknown): its own styles only.
        addStylesOf(displayBase, QString());
    }
    return options;
}

QStringList FontSelector::userInstalledFamilies() {
    static bool computed = false;
    static QStringList cached;
    if (computed) {
        return cached;
    }
    computed = true;

#ifdef Q_OS_WIN
    // Build a case-insensitive lookup of the families Qt actually exposes.
    QHash<QString, QString> knownByLower;
    for (const QString& fam : allFamilies()) {
        knownByLower.insert(fam.toLower(), fam);
    }

    // HKCU Fonts holds the fonts installed for the current user only.
    QSettings reg("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows NT\\CurrentVersion\\Fonts",
                  QSettings::NativeFormat);
    QSet<QString> seen;
    for (const QString& valueName : reg.allKeys()) {
        for (const QString& candidate : candidateFamiliesFromRegName(valueName)) {
            const auto it = knownByLower.constFind(candidate.toLower());
            if (it != knownByLower.constEnd() && !seen.contains(*it)) {
                seen.insert(*it);
                cached.append(*it);
            }
        }
    }
    cached.sort(Qt::CaseInsensitive);
#endif
    return cached;
}

QStringList FontSelector::userInstalledDisplayFamilies() {
    static bool computed = false;
    static QStringList cached;
    if (computed) {
        return cached;
    }
    computed = true;

    QSet<QString> seen;
    for (const QString& f : userInstalledFamilies()) {
        const QString base = displayBaseOf(f);
        if (!seen.contains(base)) {
            seen.insert(base);
            cached.append(base);
        }
    }
    cached.sort(Qt::CaseInsensitive);
    return cached;
}

void FontSelector::preload() {
    allFamilies();
    grouping();                      // build the family grouping
    userInstalledFamilies();
    userInstalledDisplayFamilies();
}

void FontSelector::buildPopup() {
    if (m_popup) {
        return;
    }
    // Qt::Popup makes this a top-level window that closes on an outside click and
    // grabs the keyboard so the lists' type-ahead works while it is open.
    m_popup = new QFrame(this, Qt::Popup);
    m_popup->setFrameShape(QFrame::StyledPanel);
    QVBoxLayout* layout = new QVBoxLayout(m_popup);
    layout->setContentsMargins(2, 2, 2, 2);

    m_tabs = new QTabWidget(m_popup);
    m_allList = makeFamilyList(displayFamilies());
    m_userList = makeFamilyList(userInstalledDisplayFamilies());
    m_tabs->addTab(m_allList, "All Fonts");
    m_tabs->addTab(m_userList, "User Installed");
    layout->addWidget(m_tabs);

    m_popup->resize(280, 360);
    syncListSelection();
}

QListWidget* FontSelector::makeFamilyList(const QStringList& families) {
    QListWidget* list = new QListWidget(m_popup);
    for (const QString& family : families) {
        QListWidgetItem* item = new QListWidgetItem(family, list);
        QFont rowFont(family);
        rowFont.setPointSize(kPreviewPointSize);
        item->setFont(rowFont);
    }
    connect(list, &QListWidget::itemClicked, this, &FontSelector::onItemChosen);
    return list;
}

void FontSelector::syncListSelection() {
    auto select = [this](QListWidget* list) {
        if (!list) {
            return;
        }
        list->clearSelection();
        const QList<QListWidgetItem*> matches =
            list->findItems(m_family, Qt::MatchFixedString);   // case-insensitive exact
        if (!matches.isEmpty()) {
            list->setCurrentItem(matches.first());
            list->scrollToItem(matches.first(), QAbstractItemView::PositionAtCenter);
        }
    };
    select(m_allList);
    select(m_userList);
}

void FontSelector::togglePopup() {
    buildPopup();
    if (m_popup->isVisible()) {
        m_popup->hide();
        return;
    }
    // Position the pop-up just below the button, matched to its width.
    m_popup->resize(qMax(m_button->width(), 240), m_popup->height());
    m_popup->move(m_button->mapToGlobal(QPoint(0, m_button->height())));
    syncListSelection();
    m_popup->show();
    // Focus the current tab's list so type-ahead works immediately.
    if (QListWidget* current = qobject_cast<QListWidget*>(m_tabs->currentWidget())) {
        current->setFocus();
    }
}

void FontSelector::onItemChosen(QListWidgetItem* item) {
    if (!item) {
        return;
    }
    selectFamily(item->text(), /*emitSignal=*/true);
    if (m_popup) {
        m_popup->hide();
    }
}

void FontSelector::selectFamily(const QString& family, bool emitSignal) {
    // Normalise to the canonical display-base casing if we know it.
    QString resolved = family;
    for (const QString& fam : displayFamilies()) {
        if (fam.compare(family, Qt::CaseInsensitive) == 0) {
            resolved = fam;
            break;
        }
    }

    const bool changed = (resolved != m_family);
    m_family = resolved;
    m_button->setText(m_family.isEmpty() ? "Select font ▾" : (m_family + "  ▾"));
    QFont btnFont(m_family);
    m_button->setFont(btnFont);
    syncListSelection();

    if (emitSignal && changed) {
        emit currentFontChanged(currentFont());
    }
}
