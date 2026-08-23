#pragma once
#include <QtCore/QString>
#include <QtWidgets/QWidget>

class PeerData;
namespace Window { class SessionController; }

namespace Custom {

// Instagram-like profile view
// Shows: avatar 80x80, name with verified, bio, stats (posts/followers/following), grid 3x media, highlights
class InstagramProfileWidget : public QWidget {
    Q_OBJECT
public:
    InstagramProfileWidget(QWidget *parent, not_null<PeerData*> peer, not_null<Window::SessionController*> controller);
    void refresh();

    [[nodiscard]] static bool IsEnabled();
    static void SetEnabled(bool enabled);

private:
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;

    not_null<PeerData*> _peer;
    not_null<Window::SessionController*> _controller;
    int _postsCount = 0;
    int _followersCount = 0;
    int _followingCount = 0;
    QString _bio;
    // Grid media
    struct GridItem { QImage thumb; int msgId; };
    QVector<GridItem> _grid;
    QVector<QRect> _gridRects;
    QRect _avatarRect;
    QRect _followRect;
    QRect _messageRect;
};

// Helper to decide whether to use Instagram style for a peer
[[nodiscard]] bool ShouldUseInstagramProfile(not_null<PeerData*> peer);

} // namespace Custom
