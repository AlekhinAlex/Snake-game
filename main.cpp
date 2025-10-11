#include <QApplication>
#include "views/inc/view.hpp"
#include "controllers/inc/controller.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    controller::Controller controller;
    view::View view(&controller);

    view.setWindowTitle("Snake Game");
    view.show();

    controller.startGame();

    return app.exec();
}
