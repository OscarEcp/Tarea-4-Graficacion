#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setFixedSize(400,400);

    // Se definen las 6 caras del cubo tomando los vértices en sentido antihorario para que
    // la normal apunte hacia el exterior. Para cada vértice se vuelve a usar un QVector4D.
    // Se le asigna un color a cada vértice de la cara que al final darán el color a ésta. El color final varía según las condiciones de iluminación.

    // Frontal Guinda.
    caras.append({ {QVector4D(7.5, 5, 10, 1), QVector4D(-7.5, 5, 10, 1), QVector4D(-7.5, -5, 10, 1), QVector4D(7.5, -5, 10, 1)},
                  QVector3D(0, 0, 1), QColor(93, 7, 89) });
    // Trasera Verde.
    caras.append({ {QVector4D(-7.5, 5, -10, 1), QVector4D(7.5, 5, -10, 1), QVector4D(7.5, -5, -10, 1), QVector4D(-7.5, -5, -10, 1)},
                  QVector3D(0, 0, -1), QColor(29, 153, 36) });
    // Derecha Azul.
    caras.append({ {QVector4D(7.5, 5, -10, 1), QVector4D(7.5, 5, 10, 1), QVector4D(7.5, -5, 10, 1), QVector4D(7.5, -5, -10, 1)},
                  QVector3D(1, 0, 0), QColor(59, 126, 255) });
    // Izquierda Blanca.
    caras.append({ {QVector4D(-7.5, 5, 10, 1), QVector4D(-7.5, 5, -10, 1), QVector4D(-7.5, -5, -10, 1), QVector4D(-7.5, -5, 10, 1)},
                  QVector3D(-1, 0, 0), QColor(255, 255, 255) });
    // Superior Amarilla.
    caras.append({ {QVector4D(7.5, 5, -10, 1), QVector4D(-7.5, 5, -10, 1), QVector4D(-7.5, 5, 10, 1), QVector4D(7.5, 5, 10, 1)},
                  QVector3D(0, 1, 0), QColor(255, 234, 33) });
    // Inferior Rosa.
    caras.append({ {QVector4D(7.5, -5, 10, 1), QVector4D(-7.5, -5, 10, 1), QVector4D(-7.5, -5, -10, 1), QVector4D(7.5, -5, -10, 1)},
                  QVector3D(0, -1, 0), QColor(240, 7, 131) });


    // Sección para la transformación de rotación.

    // Se crea una variable tipo timer para controlar la animación de rotación.
    timerRotacion = new QTimer(this);

    // Se usa el metodo connect para crear una conexión del timer creado con un objeto, en éste caso la ventana actual por medio de
    // una señal que aquí es de tipo Timer y se activa al terminarse el tiempo establecido.
    connect(timerRotacion, &QTimer::timeout, this, [=]() {
        // Verificamos si no se ha rotado completamente sobre el eje.
        if (anguloActual < anguloMaximo) {
            anguloActual += 5.0f; // Se rota 5 grados por cada frame o actualización de pantalla.

            // Nos aseguramos de que el ángulo de rotación no pase más de 360 grados y genere conflictos.
            // Al dar la vuelta completa se manda la señal de detener el timer para que no siga rotando.
            if (anguloActual >= anguloMaximo) {
                anguloActual = anguloMaximo;
                timerRotacion->stop();

                if (anguloActual >= 360.0f) {
                    anguloActual -= 360.0f;
                    anguloMaximo -= 360.0f;
                }
            }
            this->update(); // Se actualiza la pantalla para mostrar la nueva ubicación de los puntos.
        }
    });
}


MainWindow::~MainWindow() {
    delete ui;
}


// Método de para aplicar el modelo de Iluminación y sombreado tipo Gouraud.

QVector3D MainWindow::calcularIluminacion(QVector3D posMundo, QVector3D normal, QVector3D posCamara, QColor colorCara) {

    QVector3D vect = (posCamara - posMundo).normalized();
    // Definimos los valores de los coeficientes.
    QVector3D coefAmbiental(0.3f, 0.3f, 0.3f);
    // Aquí se tomó el valor del color de cada cara y se multiplicó por el del coeficiente que se menciona en la tarea para poder
    // observar más facilmente el color de las caras al visualizar el cubo. Además en lugar de usar el valor 0.07568 se usó 0.7568.
    // Ya que de dejarlo con 0.07 el cubo se volvía totalmente verde. Si ésa era la finalidad entonces se regresa a ése valor.
    QVector3D coefDifuso(0.7568f*colorCara.redF(), 0.61424f*colorCara.greenF(), 0.7568f*colorCara.blueF());
    QVector3D coefEspecular(0.633f, 0.727811f, 0.633f);

    float brillo = 76.8f;
    float ambienteIntensidad = 0.3f;

    // Componente Ambiental
    QVector3D colorCalculado = coefAmbiental * ambienteIntensidad;

    // Parámetros de la luz blanca
    if (luzBlanca) {
        QVector3D posLuz(20.0f, 30.0f, 40.0f);
        QVector3D colorLuz(0.8f, 0.8f, 0.8f);
        QVector3D l = (posLuz - posMundo).normalized();

        float diff = QVector3D::dotProduct(normal, l);
        if (diff > 0.0f) { // Comprobamos para evitar reflejos en caras traseras a la luz.
            QVector3D r = (2.0f * diff * normal - l).normalized();
            float spec = std::pow(std::max(0.0f, QVector3D::dotProduct(r, vect)), brillo);
            colorCalculado += coefDifuso * colorLuz * diff + coefEspecular * colorLuz * spec;
            //colorCalculado += coefDifuso * colorLuz * diff + (coefEspecular * colorLuz * spec * intensidadEspecular);
        }
    }

    // Parámetros de la luz roja.
    if (luzRoja) {
        QVector3D posLuz(20.0f, 20.0f, 40.0f);
        QVector3D colorLuz(0.8f, 0.0f, 0.0f);
        QVector3D l = (posLuz - posMundo).normalized();

        float diff = QVector3D::dotProduct(normal, l);
        if (diff > 0.0f) {
            QVector3D r = (2.0f * diff * normal - l).normalized();
            float spec = std::pow(std::max(0.0f, QVector3D::dotProduct(r, vect)), brillo);
            colorCalculado += coefDifuso * colorLuz * diff + coefEspecular * colorLuz * spec;
        }
    }

    // Aseguramos que el color se mantenga dentro del límite.
    colorCalculado.setX(std::min(1.0f, colorCalculado.x()));
    colorCalculado.setY(std::min(1.0f, colorCalculado.y()));
    colorCalculado.setZ(std::min(1.0f, colorCalculado.z()));

    return colorCalculado;
}



void MainWindow::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    painter.fillRect(this->rect(), Qt::black);

    //QVector3D cameraPos = orientacion ? QVector3D(30, 30, 40) : QVector3D(-30, -10, 30);
    QVector3D cameraPos = orientacion ? QVector3D(30, 30, 40) : QVector3D(0, 0, 40);

    QMatrix4x4 matrizE;
    matrizE.lookAt(cameraPos, QVector3D(0, 0, 0), QVector3D(0, 1, 0));

    // Matriz P. Volumen de cámara -> Plano de proyección.

    // Con perspective de QMatrix4x4 se multiplica la matriz por otra que aplica una proyección de perspectiva.
    // Con ortho de QMatrix4x4 se multiplica la matriz por otra que aplica una proyección ortográfica.
    QMatrix4x4 matrizP;
    if (perspectiva) {
        matrizP.perspective(45.0f, 1.0f, 0.1f, 100.0f);
    } else {
        matrizP.ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
    }

    // Matriz con la que se aplica la rotación de los puntos.

    // Matriz M. Permite hacer transformaciones de objetos en el volumen del mundo.
    QMatrix4x4 matrizM;
    matrizM.setToIdentity(); // Establecemos la matriz como una matriz identidad.

    // Con rotate de QMatrix4x4 se multiplica la matriz por otra que rota las coordenadas de acuerdo a un cuaternon normalizado especificado.
    matrizM.rotate(anguloActual, QVector3D(0.0f, 1.0f, 0.0f)); // Hacemos que rote sobre el eje y.


    // Realizamos la multiplicación de matrices en el orden correspondiente para obtener la transformación.
    QMatrix4x4 transformacion = matrizP * matrizE * matrizM;
    //QMatrix3x3 normalMat = matrizM.normalMatrix(); // Se requiere para rotar las normales

    for (const Cara& cara : caras) {

        // Obtenemos la normal de la cara orientada en el mundo. Y el vértice del mundo.
        QVector3D normalMundo = matrizM.mapVector(cara.normal).normalized();
        QVector3D verticeEnMundo = (matrizM * cara.v[0]).toVector3D();
        QVector3D direccionVista = (cameraPos - verticeEnMundo).normalized();


        // Se realiza una comprobación de las caras ocultas para descartar las caras que no son visibles a la vista. Basándonos en el ángulo
        // que tiene la cara hacia la cámara.
        if (QVector3D::dotProduct(normalMundo, direccionVista) <= 0) {
            continue;
        }

        QPolygonF poligono2D;
        QVector3D colorAcumulado(0,0,0);

        // Proceso de sombreado de Gouraud.
        for (int i = 0; i < 4; ++i) {
            QVector3D posMundo = (matrizM * cara.v[i]).toVector3D();

            // Calculamos el color final para el vértice actual y lo acumulamos.
            colorAcumulado += calcularIluminacion(posMundo, normalMundo, cameraPos, cara.colorBase);

            // Proyección del pipeline a 2D
            QVector4D pTransformado = transformacion * cara.v[i];
            float w = (pTransformado.w() != 0.0f) ? pTransformado.w() : 1.0f;
            float pixelX = ((pTransformado.x() / w) + 1.0f) * 0.5f * 400.0f;
            float pixelY = (1.0f - (pTransformado.y() / w)) * 0.5f * 400.0f;

            poligono2D << QPointF(pixelX, pixelY);
        }

        // Para obtener el color de la cara se realiza un promedio de aproximación con los valores obtenidos en cada vértice.
        colorAcumulado /= 4.0f;
        QColor colorCara(colorAcumulado.x() * 255, colorAcumulado.y() * 255, colorAcumulado.z() * 255);

        // Dibujamos la cara del polígono y se rellena.
        painter.setBrush(QBrush(colorCara));
        painter.setPen(Qt::NoPen);
        painter.drawPolygon(poligono2D);
    }
}


// Para controlar la vista de perspectiva y orientación de los vértices se utilizan eventos de mouse.
// Cuando se hace clic con el botón izquierdo se cambia la perspectiva de la cámara.
// Cuando se hace clic con el botón derecho se cambia la orientación del cuboide.

void MainWindow::mousePressEvent(QMouseEvent *event){
    if(event->button() == Qt::LeftButton){
        perspectiva = !perspectiva;
        event->accept();
    } else if(event->button() == Qt::RightButton){
        orientacion = !orientacion;
        event->accept();
    }
    this->update();
}


// Para controlar la rotación de los vértices del cuboide se utilza un evento de teclas.
// Cuando se presiona la tecla de la barra espaciadora el cuboide gira 90 grados sobre el eje y en 16 milisegundos.
// La rotación es independiente de la perspectiva u orientación.

void MainWindow::keyPressEvent(QKeyEvent *event) {

    if (event->key() == Qt::Key_Space) {
        anguloMaximo += 90.0f;
        if (!timerRotacion->isActive()) {
            timerRotacion->start(16);
        }
    } else if (event->key() == Qt::Key_1) { // Encendemos y apagamos la luz Blanca con la tecla
        luzBlanca = !luzBlanca;
    } else if (event->key() == Qt::Key_2) { // Encendemos y apagamos la luz Roja con la tecla
        luzRoja = !luzRoja;
    }
    // else if (event->key() == Qt::Key_Up) {// Aumentar la intensidad del brillo especular
    //     intensidadEspecular += 0.5f;
    // } else if (event->key() == Qt::Key_Down) {// Disminuir la intensidad del brillo especular
    //     intensidadEspecular -= 0.5f;

    //     // Evitamos que la intensidad sea negativa.
    //     if (intensidadEspecular < 0.0f) {
    //         intensidadEspecular = 0.0f;
    //     }
    // }
    this->update();
}
