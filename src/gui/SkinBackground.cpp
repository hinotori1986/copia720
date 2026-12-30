/* SkinBackground.cpp — ver SkinBackground.h. */
#include "SkinBackground.h"

#include <QPainter>

const QVector<SkinBackground::SkinInfo> &SkinBackground::available() {
    // Lista fija de skins internos. El primero, "Clasico", no lleva imagen.
    static const QVector<SkinInfo> list = {
        { QStringLiteral("clasico"),   QObject::tr("Clásico (sin fondo)"), QString() },
        { QStringLiteral("castillo"),  QObject::tr("Castillo nocturno"),   QStringLiteral(":/skins/castillo.png") },
        { QStringLiteral("espacial"),  QObject::tr("Espacial"),            QStringLiteral(":/skins/espacial.png") },
        { QStringLiteral("artico"),    QObject::tr("Ártico (auroras)"),    QStringLiteral(":/skins/artico.png") },
        { QStringLiteral("mazmorra"),  QObject::tr("Mazmorra de piedra"),  QStringLiteral(":/skins/mazmorra.png") },
        { QStringLiteral("synthwave"), QObject::tr("Atardecer synthwave"), QStringLiteral(":/skins/synthwave.png") },
    };
    return list;
}

SkinBackground::SkinBackground(QWidget *parent) : QWidget(parent) {
    // El fondo liso base lo da la hoja de estilo de la ventana; aqui solo
    // pintamos la imagen del skin cuando hay una.
    setSkin(QStringLiteral("clasico"));
}

void SkinBackground::setSkin(const QString &id) {
    skinId_ = id.isEmpty() ? QStringLiteral("clasico") : id;
    pix_ = QPixmap();
    for (const auto &s : available()) {
        if (s.id == skinId_) {
            if (!s.resource.isEmpty())
                pix_.load(s.resource);
            break;
        }
    }
    update();
}

void SkinBackground::setTopInset(int px) {
    if (px < 0) px = 0;
    if (px == topInset_) return;
    topInset_ = px;
    update();
}

void SkinBackground::paintEvent(QPaintEvent *) {
    if (pix_.isNull())
        return;   // Clasico: fondo liso, nada que pintar.

    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    // El skin se pinta en el área por DEBAJO de la cabecera, de modo que su
    // escena ambiental (parte alta de la imagen) quede visible justo bajo ella
    // y la niebla (parte baja de la imagen) caiga sobre la zona de los botones.
    int top = topInset_;
    int areaH = height() - top;
    if (areaH <= 0)
        return;

    // Escalar la imagen para cubrir el ancho y esa altura, conservando
    // proporción y anclando su parte superior al borde de la cabecera.
    QPixmap scaled = pix_.scaled(width(), areaH,
                                 Qt::KeepAspectRatioByExpanding,
                                 Qt::SmoothTransformation);
    int x = (width() - scaled.width()) / 2;   // centrado horizontal
    p.drawPixmap(x, top, scaled);
}
