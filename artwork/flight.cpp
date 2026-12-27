// A luminous tuft from the glassreeds, carried out of the marsh by the storm.
// Render against a fixed landscape so that stationary details stay sharp.
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>
#include <random>
#include <vector>

constexpr double tau = 2 * std::numbers::pi;
struct Spore {
    double start, altitude, depth, curl, phase;
};

static void drawSpore(QPainter &p, double size, double phase, double tilt) {
    // Project the tips around a tilted circular spore head. The down on
    // the near side crosses the far side as the stalk spins.
    p.rotate(tilt);
    p.scale(size, size);
    const double pitch = .4 * sin(phase * 2);
    // The core brightens as the filaments turn towards the viewer.
    const double radius = 1.65 + .22 * cos(phase * 2);
    QRadialGradient glow(QPointF(0, 0), radius);
    glow.setColorAt(0, QColor(152, 255, 254, 206));
    glow.setColorAt(.22, QColor(46, 234, 243, 86));
    glow.setColorAt(1, QColor(7, 152, 204, 0));
    p.setPen(Qt::NoPen);
    p.setBrush(glow);
    p.drawEllipse(QPointF(0, 0), radius, radius);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(143, 226, 230, 215), .034));
    QPainterPath stalk;
    stalk.quadTo(.095, .48, 0, 1.08);
    p.drawPath(stalk);
    p.setBrush(QColor(230, 147, 67));
    p.drawEllipse(QPointF(0, 1.08), .066, .18);
    p.setPen(QPen(QColor(255, 228, 140), .03));
    p.drawLine(QPointF(.022, .94), QPointF(.024, 1.1));
    p.setBrush(Qt::NoBrush);
    for (int j = 0; j < 34; ++j) {
        double a = phase + tau*j/34;
        double reach = .82 + .11*cos(5.0*a-phase*5);
        double x = cos(a)*reach;
        double y = -.53 + sin(a)*pitch - .09*sin(j*9.0);
        QPainterPath fiber;
        fiber.quadTo(x*.65, y*.24, x, y);
        p.setPen(QPen(QColor(92 + j%5*24, 230 + j%4*7, 250, 184), .027));
        p.drawPath(fiber);
        p.setPen(QPen(QColor(200, 255, 255, 224), .052, Qt::SolidLine, Qt::RoundCap));
        p.drawPoint(QPointF(x,y));
    }
}

int main(int argc, char **argv) {
    if (argc != 4) return 2;
    const bool loop = QString(argv[1]) == "loop";
    const int frames = loop ? 540 : 270;
    const int width = QString(argv[3]).toInt(), height = width*9/32;
    if (width != 3840 && width != 5120 && width != 7680) return 2;
    const QImage base = QImage(argv[2]).scaled(width, height, Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation).convertToFormat(QImage::Format_RGB32);
    if (base.isNull()) return 1;
    std::mt19937 rng(4571);
    auto unit = [&] { return double(rng()) / rng.max(); };
    std::vector<Spore> spores;
    for (int i = 0; i < (loop ? 29 : 41); ++i)
        spores.push_back({unit(),unit(),unit(),unit(),tau*unit()});
    std::ranges::sort(spores, {}, &Spore::depth);
    for (int f = 0; f < frames; ++f) {
        QImage frame = base.copy();
        QPainter p(&frame);
        p.setRenderHint(QPainter::Antialiasing);
        const double t = double(f) / frames;
        for (auto s : spores) {
            double near = pow(s.depth, 2.8);
            double a = tau*t;
            double drift = loop ? t+s.start : t*(.45+.40*near)+s.start-.22;
            double x = loop ? std::fmod(drift, 1.)*1.12-.06 : 1.-drift;
            double y = .09 + .82*s.altitude;
            // Each harmonic completes whole turns in the loop. The seam
            // of each individual flight path falls outside the frame.
            double eddy = (loop ? 3 : 1)*a+s.phase;
            x += .007*sin(eddy)+.009*cos(2*a+s.phase);
            y += .064*sin(eddy)+.016*sin(3*eddy);
            if (!loop) y -= t*(.32+.54*s.curl) - .18;
            // A local updraft carries the spores just above the courier.
            // Fall off to zero before the horizontal wrap in the lagoon.
            const double dx = (x - (loop ? .52 : .39)) / .095;
            const double dy = (y - (loop ? .55 : .57)) / .32;
            y -= .24 * std::exp(-dx*dx - dy*dy);
            double z = .86+.14*cos(eddy);
            double scale = height*(.004 + near*(loop ? .019 : .031))*z;
            if (x < -.054 || x > 1.054 || y < -.10 || y > 1.10) continue;
            // Attenuate near the courier and the foreground boat to keep
            // eyes and hands legible when the nearest spores pass by.
            const double clear = 1 - .88 * std::exp(-dx*dx - dy*dy);
            double visibility = loop ? 1 : std::clamp((.935-t)*4.0,0.,1.);
            p.save();
            p.setOpacity(clear*(.64+.33*near)*visibility*visibility*(3-2*visibility));
            p.translate(width*x, height*y);
            drawSpore(p,scale,s.phase+a,(loop ? 37 : -37)+24*sin(eddy)+12*cos(3*eddy+s.phase));
            p.restore();
        }
        p.end();
        if (fwrite(frame.constBits(),frame.sizeInBytes(),1,stdout) != 1) return 1;
    }
}
