#pragma once

#include <QObject>

// Vim's movement keys, for those who turn them on with vimKeys=true in
// ~/.config/folio/folio.conf: h, j, k and l are the arrows (with Shift,
// Shift+arrows, extending the selection), gg is Home and G is End. Keys
// going into a text field (the path bar, a search, a rename) stay letters,
// and so does every other letter: it still narrows the folder.
class VimKeys : public QObject {
    Q_OBJECT

public:
    explicit VimKeys(QObject *parent = nullptr);

    // Installs the keys on the application when the setting is on.
    static void install(QObject *app);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    // The first g of gg, waiting for the second.
    bool m_g = false;
};
