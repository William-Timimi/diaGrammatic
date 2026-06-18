#pragma once

#include <QWidget>
#include <QFont>
#include <QString>
#include <QStringList>

class QPushButton;
class QFrame;
class QTabWidget;
class QListWidget;
class QListWidgetItem;

/**
 * FontStyleOption
 *
 * One selectable entry in the text-style editor's "Style" combo. Because Windows
 * exposes weight/width variants of a typeface as SEPARATE families (e.g. "Roboto",
 * "Roboto Light", "Roboto Black", "Roboto Condensed"), FontSelector groups those
 * siblings under a single base name ("Roboto") in the font drop-down and lets the
 * user pick the specific variant here. Each option therefore resolves to a concrete
 * (family, style) pair that QFontDatabase::font() can realise:
 *   - label  : what the user sees, e.g. "Light", "Black", "Condensed Italic".
 *   - family : the actual QFontDatabase family to use, e.g. "Roboto Light".
 *   - style  : the QFontDatabase style WITHIN that family ("" / "Regular" = default,
 *              else "Italic", "Bold", ...).
 */
struct FontStyleOption {
    QString label;
    QString family;
    QString style;
};

/**
 * FontSelector
 *
 * A drop-down font picker used by the Style Guide text-style editor. It behaves
 * like a lightweight, tabbed replacement for QFontComboBox:
 *
 *   - A button shows the currently-selected family (rendered in that family) with
 *     a "▾" affordance. Clicking it opens a pop-up.
 *   - The pop-up has a QTabWidget at the top with two tabs:
 *       "All Fonts"      -> every family known to QFontDatabase, GROUPED (see
 *                           below).
 *       "User Installed" -> only the families the CURRENT USER installed (see
 *                           userInstalledFamilies()), grouped; empty if none / not
 *                           on Windows.
 *     Each tab is a list of families, each row drawn in its own font.
 *
 * Family grouping: weight/width variants that Windows reports as separate families
 * ("Roboto", "Roboto Light", "Roboto Black", ...) are folded into a single base
 * entry ("Roboto") in the lists. The base is the common prefix once a trailing
 * "style word" (Light, Bold, Black, Condensed, Italic, ...) is stripped; families
 * are grouped only when two or more share that prefix. The specific variant is then
 * chosen in the text-style editor's "Style" combo, built from styleOptionsFor().
 * The drop-down therefore deals in DISPLAY-BASE names; currentFamily() is a base,
 * and the actual family to render comes from the chosen FontStyleOption.
 *   - Picking a row selects that family, closes the pop-up and emits
 *     currentFontChanged(). The lists have the standard view type-ahead: while the
 *     pop-up is open, typing letters jumps/scrolls to the first matching family.
 *
 * The picker is a drop-in for the QFontComboBox API the property editor used
 * before: currentFont()/setCurrentFont()/currentFontChanged(QFont). Only the
 * font FAMILY is tracked (size/weight live elsewhere on the component).
 *
 * Selecting programmatically (setCurrentFont) updates the button + list selection
 * but does NOT emit currentFontChanged(); only a user pick emits it.
 */
class FontSelector : public QWidget {
    Q_OBJECT

public:
    explicit FontSelector(QWidget* parent = nullptr);

    // The selected family wrapped in a QFont (size/weight are QFont defaults).
    QFont currentFont() const;
    // The selected font family name (may be empty before any selection).
    QString currentFamily() const { return m_family; }
    // Selects font.family() (matched case-insensitively against the known
    // families; if absent, the family is still stored and shown). Updates the
    // button label and list selection. Does NOT emit currentFontChanged().
    void setCurrentFont(const QFont& font);

    // All font families known to QFontDatabase, computed once and cached (the first
    // QFontDatabase::families() call is the slow part of opening the drop-down).
    // Subsequent calls return the cached list. Safe to call repeatedly.
    static const QStringList& allFamilies();

    // The grouped DISPLAY family names shown in the "All Fonts" list: grouped bases
    // (e.g. "Roboto") plus families that don't group, sorted and de-duplicated.
    // Cached. See the family-grouping note above.
    static const QStringList& displayFamilies();

    // The grouped display name a real family folds into: e.g. "Roboto Light" ->
    // "Roboto"; an ungrouped family (or an unknown one) maps to itself. Used to
    // show the correct base in the drop-down for a component's stored family.
    static QString displayBaseOf(const QString& family);

    // The style/variant options offered for a display base, in display order
    // (base/Regular first). For a grouped base these span every sibling family;
    // for an ungrouped family they are that family's QFontDatabase::styles(). Labels
    // are de-duplicated. Used to build the text-style editor's "Style" combo.
    static QList<FontStyleOption> styleOptionsFor(const QString& displayBase);

    // Font families installed for the CURRENT USER only. On Windows these come
    // from the HKEY_CURRENT_USER ...\Windows NT\CurrentVersion\Fonts registry key
    // (per-user font installs; system/all-user fonts live under HKLM and are
    // excluded), filtered to families QFontDatabase actually exposes, de-duplicated
    // and sorted. Returns an empty list on non-Windows platforms or if none are
    // found. Computed once and cached. Static so it is unit-testable without
    // constructing a widget.
    static QStringList userInstalledFamilies();

    // The grouped display names for the user-installed fonts (userInstalledFamilies()
    // mapped through displayBaseOf(), de-duplicated, sorted). Shown in the "User
    // Installed" tab.
    static QStringList userInstalledDisplayFamilies();

    // Warm the cached font lists (allFamilies()/userInstalledFamilies()) so the
    // first drop-down opens instantly. Cheap if already warmed. Intended to be
    // called shortly after the program starts (e.g. a queued call from main()), so
    // the cost is paid in the background rather than on first use. Runs on the
    // calling thread; call it on the GUI thread.
    static void preload();

signals:
    // Emitted only when the USER picks a family from the pop-up (not on
    // setCurrentFont()). Carries the selected family wrapped in a QFont.
    void currentFontChanged(const QFont& font);

private slots:
    // Toggles the pop-up open/closed (button click).
    void togglePopup();
    // A list row was activated/clicked: select its family, emit, close the pop-up.
    void onItemChosen(QListWidgetItem* item);

private:
    void buildPopup();                                   // Lazily builds the pop-up + lists.
    QListWidget* makeFamilyList(const QStringList& families);  // One tab's list, rows drawn in-font.
    void selectFamily(const QString& family, bool emitSignal); // Apply a selection (optionally emit).
    void syncListSelection();                            // Highlight m_family in both lists.

    QString m_family;            // Currently-selected family.
    QPushButton* m_button;       // The visible drop-down button.
    QFrame* m_popup;             // Pop-up window (Qt::Popup); null until first opened.
    QTabWidget* m_tabs;          // "All Fonts" / "User Installed" tabs inside the pop-up.
    QListWidget* m_allList;      // All-families list (first tab).
    QListWidget* m_userList;     // User-installed-families list (second tab).
};
