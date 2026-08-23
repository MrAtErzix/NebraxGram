#include "custom/custom_instagram_profile.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "data/data_peer.h"
#include "data/data_user.h"
#include "data/data_channel.h"
#include "data/data_photo.h"
#include "data/data_session.h"
#include "history/history.h"
#include "main/main_session.h"
#include "window/window_session_controller.h"
#include "ui/painter.h"
#include "ui/widgets/buttons.h"
#include "styles/style_profile.h"
#include "styles/style_chat.h"

namespace Custom {

static constexpr auto kInstaEnabledKey = std::string_view("custom_insta_profile");

bool InstagramProfileWidget::IsEnabled() {
    return Core::App().settings().readPref<bool>(kInstaEnabledKey, true);
}
void InstagramProfileWidget::SetEnabled(bool enabled) {
    Core::App().settings().writePref<bool>(kInstaEnabledKey, enabled);
}
bool ShouldUseInstagramProfile(not_null<PeerData*> peer) {
    if (!InstagramProfileWidget::IsEnabled()) return false;
    // Use for users and small channels, not for large megagroups
    if (peer->isUser()) return true;
    if (auto ch = peer->asChannel(); ch && !ch->isMegagroup()) return true;
    return false;
}

InstagramProfileWidget::InstagramProfileWidget(QWidget *parent, not_null<PeerData*> peer, not_null<Window::SessionController*> controller)
: QWidget(parent), _peer(peer), _controller(controller) {
    setMouseTracking(true);
    refresh();
    // Listen for peer updates
    peer->session().changes().peerUpdated(
    ) | rpl::filter([=](const Data::PeerUpdate &u){ return u.peer == peer; }
    ) | rpl::on_next([=]{ refresh(); update(); }, lifetime());
}

void InstagramProfileWidget::refresh() {
    if (auto user = _peer->asUser()) {
        _bio = user->about();
        // Mock stats from user fields – in real use fetch from API (followers not in TG, use approximations)
        _postsCount = 0;
        if (auto h = user->owner().historyLoaded(user->id)) {
            _postsCount = h->loadedAtBottom() ? h->size() : 0;
        }
        _followersCount = user->isContact() ? 1 : 0; // placeholder
        _followingCount = 0;
        // Grid: last 9 photos
        _grid.clear();
        if (auto h = user->owner().historyLoaded(user->id)) {
            // iterate last messages with photo
            // simplified: just add placeholder rects
            for (int i=0;i<9 && i < h->size(); ++i) _grid.push_back({});
        }
    } else if (auto ch = _peer->asChannel()) {
        _bio = ch->about();
        _postsCount = ch->membersCount();
        _followersCount = ch->membersCount();
        _followingCount = 0;
    }
}

void InstagramProfileWidget::paintEvent(QPaintEvent *e) {
    Q_UNUSED(e);
    Painter p(this);
    p.fillRect(rect(), QColor(255,255,255));
    const auto w = width();
    // Header: avatar left, stats right
    const auto avatarSize = 86;
    _avatarRect = QRect(20, 20, avatarSize, avatarSize);
    // Avatar circle
    p.setRenderHint(QPainter::Antialiasing);
    // Gradient border like Instagram (orange->pink->purple)
    QLinearGradient grad(_avatarRect.topLeft(), _avatarRect.bottomRight());
    grad.setColorAt(0, QColor(255, 120, 0));
    grad.setColorAt(0.5, QColor(255, 0, 128));
    grad.setColorAt(1, QColor(128, 0, 255));
    p.setPen(QPen(QBrush(grad), 3));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(_avatarRect);
    // Inner avatar
    auto inner = _avatarRect.marginsRemoved(QMargins(3,3,3,3));
    _peer->paintUserpic(p, inner.x(), inner.y(), inner.width());
    // Name + verified
    const auto name = _peer->name();
    p.setPen(QColor(38,38,38));
    p.setFont(QFont("Arial", 16, QFont::Bold));
    p.drawText(QPoint(inner.right()+20, 45), name);
    // Bio
    p.setPen(QColor(80,80,80));
    p.setFont(QFont("Arial", 10));
    const auto bioRect = QRect(inner.right()+20, 60, w - inner.right() - 40, 60);
    p.drawText(bioRect, Qt::TextWordWrap, _bio.isEmpty() ? u"Bio not set — add in Edit Profile"_q : _bio);
    // Stats row
    p.setPen(QColor(38,38,38));
    p.setFont(QFont("Arial", 10, QFont::Bold));
    const auto statsY = 120;
    const auto colW = (w - 40)/3;
    auto drawStat = [&](int col, const QString &count, const QString &label){
        const auto x = 20 + col*colW;
        p.setFont(QFont("Arial", 14, QFont::Bold));
        p.drawText(QRect(x, statsY, colW, 20), Qt::AlignCenter, count);
        p.setFont(QFont("Arial", 9));
        p.setPen(QColor(120,120,120));
        p.drawText(QRect(x, statsY+18, colW, 14), Qt::AlignCenter, label);
        p.setPen(QColor(38,38,38));
    };
    drawStat(0, QString::number(_postsCount), u"публикаций"_q);
    drawStat(1, QString::number(_followersCount), u"подписчиков"_q);
    drawStat(2, QString::number(_followingCount), u"подписок"_q);
    // Buttons
    _messageRect = QRect(20, statsY+45, (w-50)/2, 32);
    _followRect = QRect(_messageRect.right()+10, statsY+45, (w-50)/2, 32);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 149, 246));
    p.drawRoundedRect(_messageRect, 8, 8);
    p.setBrush(QColor(240,240,240));
    p.drawRoundedRect(_followRect, 8, 8);
    p.setPen(QColor(255,255,255));
    p.setFont(QFont("Arial", 10, QFont::Bold));
    p.drawText(_messageRect, Qt::AlignCenter, u"Сообщение"_q);
    p.setPen(QColor(38,38,38));
    p.drawText(_followRect, Qt::AlignCenter, u"Подписаться"_q);
    // Grid 3x
    const auto gridTop = statsY + 90;
    const auto gap = 3;
    const auto cell = (w - gap*2)/3;
    _gridRects.clear();
    for (int i=0;i<9;++i) {
        const auto row = i/3, col = i%3;
        const auto r = QRect(col*(cell+gap), gridTop + row*(cell+gap), cell, cell);
        _gridRects.push_back(r);
        p.setPen(Qt::NoPen);
        // Alternate placeholder colors like Instagram
        const auto colors = std::vector<QColor>{ QColor(240,240,240), QColor(250,250,250), QColor(230,230,230) };
        p.setBrush(colors[i%3]);
        p.drawRect(r);
        // If we have thumb, draw it
        if (i < _grid.size() && !_grid[i].thumb.isNull()) {
            p.drawImage(r, _grid[i].thumb);
        } else {
            // icon placeholder
            p.setPen(QColor(180,180,180));
            p.setFont(QFont("Arial", 20));
            p.drawText(r, Qt::AlignCenter, u"⊞"_q);
        }
    }
    // Highlights row (stories)
    p.setPen(QColor(200,200,200));
    p.drawLine(0, gridTop-10, w, gridTop-10);
}

void InstagramProfileWidget::mousePressEvent(QMouseEvent *e) {
    if (_messageRect.contains(e->pos())) {
        _controller->showPeerHistory(_peer, Window::SectionShow::Way::Forward);
    } else if (_followRect.contains(e->pos())) {
        // Follow = add contact or join channel
        if (auto user = _peer->asUser()) {
            _peer->session().api().request(MTPcontacts_AddContact(
                user->inputUser(), MTP_string(""), MTP_string(user->firstName()), MTP_string(user->lastName()), MTP_string(user->phone())
            )).send();
        } else if (auto ch = _peer->asChannel()) {
            _peer->session().api().request(MTPchannels_JoinChannel(ch->inputChannel())).send();
        }
    } else {
        for (int i=0;i<_gridRects.size();++i) if (_gridRects[i].contains(e->pos())) {
            // open media viewer for that msg
            break;
        }
    }
}

} // namespace Custom
