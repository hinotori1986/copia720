/* BadgePill.h — Pastilla (QPushButton) con una pequeña etiqueta en diagonal
 * en la esquina inferior derecha, para marcar a qué sistema pertenece el
 * formato: "MSX" o "PC".
 *
 * Hereda de QPushButton para conservar intacto todo el comportamiento actual
 * de las pastillas (checkable, estilos CSS, borde amarillo al seleccionar,
 * conexiones). Sólo añade el dibujo del texto diagonal encima.
 */
#ifndef BADGEPILL_H
#define BADGEPILL_H

#include <QPushButton>
#include <QString>

class BadgePill : public QPushButton {
    Q_OBJECT
public:
    BadgePill(const QString &text, const QString &badge, QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *ev) override;

private:
    QString badge_;   // texto de la esquina ("MSX", "PC"); vacío = sin etiqueta
};

#endif // BADGEPILL_H
