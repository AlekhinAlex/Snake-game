#pragma once

#include <QWidget>
#include <QPainter>
#include <QKeyEvent>
#include "../../models/inc/gameState.hpp"
#include "../../controllers/inc/controller.hpp"

namespace view
{
    class View : public QWidget
    {
        Q_OBJECT

    public:
        explicit View(controller::Controller *controller, QWidget *parent = nullptr);
        ~View() override = default;

    public slots:
        void onGameStateChanged(const game::GameState &state);

    protected:
        void paintEvent(QPaintEvent *event) override;
        void keyPressEvent(QKeyEvent *event) override;

    private:
        void drawSnake(QPainter &painter);
        void drawFood(QPainter &painter);
        void drawGrid(QPainter &painter);
        void drawScore(QPainter &painter);

        controller::Controller *controller_;
        game::GameState gameState_;
        bool hasGameState_ = false;

        static const int CELL_SIZE = 30;
    };
}
