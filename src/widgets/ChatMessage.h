#pragma once

#include <QString>
#include <QDateTime>
#include <utility>

/**
 * ChatMessage
 * -----------
 * The model for a single entry shown in the ChatPanel's message list (PRD
 * Section 6). It is a pure data struct with no UI or AI knowledge: the panel
 * renders it, and later tasks (message input, AI wiring, revert) read/write it.
 *
 * A chat entry carries:
 *   - sender     who produced the entry (the user, the AI provider, or the
 *                application itself for system/status notices);
 *   - text       the message body to display;
 *   - timestamp  when the entry was created (PRD: "Each chat message/action has
 *                a timestamp"). Defaults to the current time for the factory
 *                helpers; pass an explicit value when a deterministic timestamp
 *                is needed (e.g. in tests or when restoring a saved transcript).
 *
 * This type intentionally models only user/AI/system text messages. Logged user
 * ACTIONS (created document, added element, …) are a separate model added by the
 * next Section 6 task; the panel will render both kinds in one timeline.
 *
 * Construct entries with the user()/ai()/system() factories rather than setting
 * the sender by hand, so call sites read clearly. senderLabel() and
 * formattedTime() provide ready-to-display strings for rendering.
 */

// Who produced a chat entry.
enum class ChatMessageSender {
    User,    // typed by the user
    Ai,      // a reply from the enabled AI provider
    System   // an app-generated notice (errors, status, etc.)
};

struct ChatMessage {
    ChatMessageSender sender = ChatMessageSender::User;
    QString text;            // the message body shown in the chat
    QDateTime timestamp;     // when the entry was created

    ChatMessage() = default;
    ChatMessage(ChatMessageSender sender_, QString text_, QDateTime timestamp_)
        : sender(sender_), text(std::move(text_)), timestamp(std::move(timestamp_)) {}

    // Factory helpers. The timestamp defaults to the current local time; pass an
    // explicit QDateTime to override it (deterministic tests, restored history).
    static ChatMessage user(const QString& text,
                            const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ChatMessage(ChatMessageSender::User, text, timestamp);
    }
    static ChatMessage ai(const QString& text,
                          const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ChatMessage(ChatMessageSender::Ai, text, timestamp);
    }
    static ChatMessage system(const QString& text,
                              const QDateTime& timestamp = QDateTime::currentDateTime()) {
        return ChatMessage(ChatMessageSender::System, text, timestamp);
    }

    // A short, human-readable label for the sender, for rendering the entry's
    // heading: "You" / "AI" / "System".
    QString senderLabel() const {
        switch (sender) {
            case ChatMessageSender::User:   return QStringLiteral("You");
            case ChatMessageSender::Ai:     return QStringLiteral("AI");
            case ChatMessageSender::System: return QStringLiteral("System");
        }
        return QString();
    }

    // The timestamp formatted as a 24-hour "HH:mm" wall-clock string for display
    // (empty if the timestamp is invalid).
    QString formattedTime() const {
        return timestamp.isValid() ? timestamp.toString(QStringLiteral("HH:mm")) : QString();
    }
};
