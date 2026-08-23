#include "custom/custom_nick_animations.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "data/data_peer.h"
#include "data/data_user.h"
#include "ui/painter.h"
#include "ui/text/text.h"
#include <QtCore/QTimer>
#include <QtGui/QLinearGradient>

namespace Custom {

static constexpr auto kNickAnimEnabledKey = std::string_view("custom_nick_anim_enabled");

bool IsNickAnimationsEnabled() {
    return Core::App().settings().readPref<bool>(kNickAnimEnabledKey, true);
}
void SetNickAnimationsEnabled(bool enabled) {
    Core::App().settings().writePref<bool>(kNickAnimEnabledKey, enabled);
}

static QString NickKey(not_null<PeerData*> peer) {
    return u"nick_style_%1"_q.arg(peer->id.value);
}

NickStyle GetNickStyle(not_null<PeerData*> peer) {
    auto s = NickStyle();
    const auto key = NickKey(peer).toStdString();
    s.anim = static_cast<NickAnimation>(Core::App().settings().readPref<int>(key + "_anim", 0));
    const auto c1 = Core::App().settings().readPref<QString>(key + "_c1", QString());
    const auto c2 = Core::App().settings().readPref<QString>(key + "_c2", QString());
    if (!c1.isEmpty()) s.color1 = QColor(c1);
    if (!c2.isEmpty()) s.color2 = QColor(c2);
    s.speedMs = Core::App().settings().readPref<int>(key + "_speed", 2000);
    return s;
}
void SetNickStyle(not_null<PeerData*> peer, NickStyle style) {
    const auto key = NickKey(peer).toStdString();
    Core::App().settings().writePref<int>(key + "_anim", int(style.anim));
    Core::App().settings().writePref<QString>(key + "_c1", style.color1.name());
    Core::App().settings().writePref<QString>(key + "_c2", style.color2.name());
    Core::App().settings().writePref<int>(key + "_speed", style.speedMs);
    Core::App().saveSettingsDelayed();
}
bool HasNickAnimation(not_null<PeerData*> peer) {
    return IsNickAnimationsEnabled() && GetNickStyle(peer).anim != NickAnimation::None;
}

QString NickAnimationName(NickAnimation a) {
    switch(a){
    case NickAnimation::None: return u"Нет"_q;
    case NickAnimation::Rainbow: return u"Радуга"_q;
    case NickAnimation::Gradient: return u"Градиент"_q;
    case NickAnimation::Glow: return u"Свечение"_q;
    case NickAnimation::Shake: return u"Тряска"_q;
    case NickAnimation::Pulse: return u"Пульс"_q;
    case NickAnimation::Neon: return u"Неон"_q;
    }
    return u"Нет"_q;
}

void PaintNickWithAnimation(Painter &p, not_null<PeerData*> peer, const QString &text, int x, int y, int outerWidth) {
    const auto style = GetNickStyle(peer);
    if (!IsNickAnimationsEnabled() || style.anim == NickAnimation::None) {
        p.setPen(QColor(38,38,38));
        p.drawText(x, y, text);
        return;
    }
    // Simple implementation for gradient/rainbow/glow
    if (style.anim == NickAnimation::Gradient || style.anim == NickAnimation::Rainbow) {
        const auto w = QFontMetrics(p.font()).horizontalAdvance(text);
        QLinearGradient grad(x, y-12, x+w, y);
        // animate phase via current ms
        const auto phase = (crl::now() % style.speedMs) / float(style.speedMs);
        // shift colors
        auto c1 = style.color1, c2 = style.color2;
        if (style.anim == NickAnimation::Rainbow) {
            const auto hueShift = int(phase*360) % 360;
            c1 = QColor::fromHsv(hueShift, 255, 255);
            c2 = QColor::fromHsv((hueShift+60)%360, 255, 255);
        } else {
            // gradient with moving offset
            grad.setColorAt(std::fmod(phase,1.0), c1);
            grad.setColorAt(std::fmod(phase+0.5,1.0), c2);
            p.setPen(QPen(QBrush(grad), 1));
            p.drawText(x, y, text);
            return;
        }
        grad.setColorAt(0, c1);
        grad.setColorAt(1, c2);
        p.setPen(QPen(QBrush(grad), 1));
        p.drawText(x, y, text);
    } else if (style.anim == NickAnimation::Glow) {
        p.setPen(style.color2);
        for (int dx=-1; dx<=1; ++dx) for (int dy=-1; dy<=1; ++dy) if(dx||dy) p.drawText(x+dx, y+dy, text);
        p.setPen(style.color1);
        p.drawText(x, y, text);
    } else if (style.anim == NickAnimation::Neon) {
        p.setPen(QColor(0,0,0,80));
        p.drawText(x+1, y+1, text);
        p.setPen(style.color1);
        p.drawText(x, y, text);
    } else {
        p.setPen(style.color1);
        p.drawText(x, y, text);
    }
}

NickPreviewWidget::NickPreviewWidget(QWidget *parent, not_null<PeerData*> peer)
: QWidget(parent), _peer(peer) {
    setFixedHeight(40);
    _anim = new QPropertyAnimation(this, "phase");
    _anim->setDuration(2000);
    _anim->setLoopCount(-1);
    _anim->setStartValue(0.f);
    _anim->setEndValue(1.f);
    connect(_anim, &QPropertyAnimation::valueChanged, this, [this]{ update(); });
}
void NickPreviewWidget::setStyle(NickStyle s){
    _style = s;
    if (s.anim != NickAnimation::None && IsNickAnimationsEnabled()) {
        _anim->setDuration(s.speedMs);
        _anim->start();
    } else _anim->stop();
    update();
}
void NickPreviewWidget::paintEvent(QPaintEvent *e){
    Q_UNUSED(e);
    Painter p(this);
    p.fillRect(rect(), QColor(255,255,255));
    PaintNickWithAnimation(p, _peer, _peer->name(), 10, 25, width());
}

} // namespace Custom
