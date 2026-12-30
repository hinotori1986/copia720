/* SkinBackground.h — Widget central que pinta un "skin" (fondo decorativo)
 * en el area blanca de la ventana, detras de la cabecera y los iconos.
 *
 * Los skins son imagenes internas empotradas en los recursos Qt, bajo el
 * prefijo /skins. No se cargan skins externos.
 * No se cargan skins externos: el selector solo ofrece los disponibles.
 *
 * El fondo se escala para cubrir todo el ancho y se ancla arriba, de modo que
 * la escena ambiental queda en la zona alta y la niebla inferior (ya incluida
 * en cada imagen) aclara la franja de los botones para no restarles claridad.
 */
/* (selector de skin: ver el combo "Fondo" en MainWindow::buildHeader) */
#ifndef SKINBACKGROUND_H
#define SKINBACKGROUND_H

#include <QWidget>
#include <QPixmap>
#include <QString>
#include <QVector>

class SkinBackground : public QWidget {
    Q_OBJECT
public:
    explicit SkinBackground(QWidget *parent = nullptr);

    /* Identificadores internos de los skins disponibles, en orden de menu.
     * El indice 0 es siempre "Clasico" (sin imagen, fondo liso). */
    struct SkinInfo { QString id; QString label; QString resource; };
    static const QVector<SkinInfo> &available();

    /* Elegir skin por su id (p.ej. "castillo"); "" o "clasico" = sin fondo. */
    void setSkin(const QString &id);
    QString skinId() const { return skinId_; }

    /* Margen superior (px) que ocupa la cabecera azul: el skin se pinta por
     * DEBAJO de esa franja, para que su escena no quede tapada por ella. */
    void setTopInset(int px);

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QString skinId_;
    QPixmap pix_;        // imagen del skin actual (vacia si Clasico)
    int topInset_ = 0;   // franja superior reservada a la cabecera
};

#endif // SKINBACKGROUND_H
