#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPaintEvent>
#include <QVector4D>
#include <QVector3D>
#include <QMatrix4x4>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QTimer>
#include <QColor>
#include <QVector>
#include <QPainter>
#include <QPolygonF>
#include <cmath>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE


// Estructura para agrupar los vértices de cada cara, normal y su color base.
struct Cara {
    QVector4D v[4];
    QVector3D normal;
    QColor colorBase;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    // Declaramos las variables para controlar la perspectiva y la orientación de la cámara.
    bool perspectiva = true;
    bool orientacion = true;

    // Variables para controlar las luces.
    bool luzBlanca = true;
    bool luzRoja = true;

    // Variable para controlar la intensidad especular.
    float intensidadEspecular = 1.0f;

    // Guardamos la lista de caras en en lugar de un grupo de vértices.
    QVector<Cara> caras;

    // Variables para la animación de rotación de los puntos.
    QTimer *timerRotacion; // Usamos QTimer para crear un temporizador que actualice la ventana varias veces dentro de
                           // un tiempo definido para simular el efecto de movimiento.
    // Variables para controlar el ángulo de rotación de los puntos.
    float anguloActual = 0.0f;
    float anguloMaximo = 0.0f;

    // Función del modelo de iluminación
    QVector3D calcularIluminacion(QVector3D posMundo, QVector3D normal, QVector3D posCamara, QColor colorCara);

protected:
    void paintEvent(QPaintEvent *event) override;
    // Declaramos los eventos para controlar el uso de las teclas y los botonos del mouse.
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
};




#endif // MAINWINDOW_H
