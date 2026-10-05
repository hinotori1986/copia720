/* BadgePill.cpp — ver BadgePill.h. */
#include "BadgePill.h"

#include <QPainter>
#include <QPaintEvent>

BadgePill::BadgePill(const QString &text, const QString &badge, QWidget *parent)
    : QPushButton(text, parent), badge_(badge) {}

void BadgePill::paintEvent(QPaintEvent *ev) {
    // 1) Dibujo normal del botón (fondo, borde, texto, estado checked...).
    QPushButton::paintEvent(ev);

    if (badge_.isEmpty())
        return;

    // 2) Encima, la etiqueta diagonal en la esquina inferior derecha.
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Color del texto: que contraste tanto sobre fondo azul (no seleccionada)
    // como sobre fondo blanco (seleccionada). Usamos un gris azulado que se
    // ve bien en ambos, con algo de transparencia para no competir con el
    // texto principal.
    QColor col = isChecked() ? QColor(90, 110, 130, 200)
                             : QColor(255, 255, 255, 170);

    // La fuente del botón puede estar definida en píxeles (pointSizeF()==-1)
    // o en puntos. Calculamos un tamaño de badge válido en cualquier caso.
    QFont f = font();
    int px = f.pixelSize();
    if (px > 0) {
        f.setPixelSize(qMax(8, (int)(px * 0.75)));
    } else {
        double pt = f.pointSizeF();
        f.setPointSizeF(pt > 0 ? pt * 0.75 : 8.0);
    }
    f.setBold(true);
    p.setFont(f);
    p.setPen(col);

    // Colocar el texto en diagonal en la esquina inferior derecha. El ancla se
    // mete hacia dentro lo justo para que el texto girado quepa completo dentro
    // del botón (si estuviera pegado a la esquina, se recortaría).
    QFontMetrics fm(f);
    int tw = fm.horizontalAdvance(badge_);
    int th = fm.height();
    // Distancia diagonal que ocupará el texto; reservamos ese espacio desde la
    // esquina inferior derecha hacia el centro.
    double diag = tw * 0.707;   // cos45 ~ 0.707
    p.save();
    // Ancla: esquina inferior derecha, retranqueada por la mitad de la diagonal
    // y un pequeño margen, y subida un poco para que la base del texto no toque
    // el borde inferior.
    double ax = width()  - diag / 2.0 - 2;
    double ay = height() - diag / 2.0 - th * 0.15 - 2;
    p.translate(ax, ay);
    p.rotate(-45);
    // Centrar el texto sobre el ancla a lo largo de la diagonal.
    p.drawText(-tw / 2, 0, badge_);
    p.restore();
}
