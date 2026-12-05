#include "vimkeys.h"

#include <QCoreApplication>
#include <QInputMethodQueryEvent>
#include <QKeyEvent>
#include <QSettings>
#include <QWindow>

VimKeys::VimKeys(QObject *parent) : QObject(parent) {}

void VimKeys::install(QObject *app) {
    if (QSettings().value("vimKeys", false).toBool())
        app->installEventFilter(new VimKeys(app));
}

// Whether the window's keys go into a text field.
static bool typing(QWindow *window) {
    QObject *focus = window->focusObject();
    if (!focus)
        return false;
    QInputMethodQueryEvent query(Qt::ImEnabled);
    QCoreApplication::sendEvent(focus, &query);
    return query.value(Qt::ImEnabled).toBool();
}

bool VimKeys::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() != QEvent::KeyPress && event->type() != QEvent::KeyRelease)
        return false;
    // Keys come to the window first; the items it passes them on to are
    // left alone.
    auto *window = qobject_cast<QWindow *>(watched);
    if (!window)
        return false;
    auto *key = static_cast<QKeyEvent *>(event);
    const bool press = event->type() == QEvent::KeyPress;
    const Qt::KeyboardModifiers modifiers = key->modifiers() & ~Qt::KeypadModifier;
    const bool shift = modifiers == Qt::ShiftModifier;
    if ((modifiers != Qt::NoModifier && !shift) || typing(window)) {
        if (press)
            m_g = false;
        return false;
    }

    int to = 0;
    switch (key->key()) {
    case Qt::Key_H: to = Qt::Key_Left; break;
    case Qt::Key_J: to = Qt::Key_Down; break;
    case Qt::Key_K: to = Qt::Key_Up; break;
    case Qt::Key_L: to = Qt::Key_Right; break;
    case Qt::Key_G:
        if (shift) {
            to = Qt::Key_End;
            break;
        }
        // gg: the first g waits, the second goes to the top.
        if (!press)
            return true;
        if (!m_g) {
            m_g = true;
            return true;
        }
        to = Qt::Key_Home;
        break;
    default:
        if (press)
            m_g = false;
        return false;
    }
    if (press)
        m_g = false;

    // G is End itself, not Shift+End, which would extend the selection.
    const Qt::KeyboardModifiers sent = key->key() == Qt::Key_G ? Qt::NoModifier : modifiers;
    QKeyEvent replacement(event->type(), to, sent, QString(), key->isAutoRepeat(), key->count());
    QCoreApplication::sendEvent(window, &replacement);
    return true;
}
