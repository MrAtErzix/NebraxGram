#pragma once
#include <QtCore/QString>
#include <QtGui/QColor>
#include <QtCore/QPropertyAnimation>
#include <QtWidgets/QWidget>

class PeerData;

namespace Custom {

// Client-side nick animations (gradient, rainbow, glow, shake)
// Works purely locally – other users see normal name
enum class NickAnimation : uchar {
    None = 0,
    Rainbow,    // hue shift
    Gradient,   // left->right gradient
    Glow,       // outer glow
    Shake,      // horizontal shake on hover
    Pulse,      // scale pulse
    Neon,       // neon outline
};

struct NickStyle {
    NickAnimation anim = NickAnimation::None;
    QColor color1 = QColor(0,149,246);
    QColor color2 = QColor(255,0,128);
    int speedMs = 2000; // cycle
};

[[nodiscard]] NickStyle GetNickStyle(not_null<PeerData*> peer);
void SetNickStyle(not_null<PeerData*> peer, NickStyle style);
[[nodiscard]] bool HasNickAnimation(not_null<PeerData*> peer);

// Renderer helper – call from paint where name is drawn
void PaintNickWithAnimation(Painter &p, not_null<PeerData*> peer, const QString &text, int x, int y, int outerWidth);
QString NickAnimationName(NickAnimation a);

// Settings: global toggle
[[nodiscard]] bool IsNickAnimationsEnabled();
void SetNickAnimationsEnabled(bool enabled);

// For settings UI: animate preview
class NickPreviewWidget : public QWidget {
    Q_OBJECT
public:
    NickPreviewWidget(QWidget *parent, not_null<PeerData*> peer);
    void setStyle(NickStyle s);
protected:
    void paintEvent(QPaintEvent *e) override;
private:
    not_null<PeerData*> _peer;
    NickStyle _style;
    QPropertyAnimation *_anim = nullptr;
    float _phase = 0;
};

} // namespace Custom
