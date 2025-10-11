#include "../inc/view.hpp"
#include <QPainter>
#include <QKeyEvent>

namespace view
{
    View::View(controller::Controller *controller, QWidget *parent)
        : QWidget(parent), controller_(controller)
    {
        setFixedSize(600, 600);
        setFocusPolicy(Qt::StrongFocus);

        connect(controller_, &controller::Controller::gameStateChanged,
                this, &View::onGameStateChanged);
    }

    void View::onGameStateChanged(const game::GameState &state)
    {
        gameState_ = state;
        hasGameState_ = true;
        update();
    }

    void View::paintEvent(QPaintEvent *event)
    {
        Q_UNUSED(event)

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        painter.fillRect(rect(), QColor(30, 30, 30));

        if (!hasGameState_)
        {
            return;
        }

        drawGrid(painter);
        drawSnake(painter);
        drawFood(painter);
        drawScore(painter);
    }

    void View::keyPressEvent(QKeyEvent *event)
    {
        controller_->handleKeyPress(event->key());
    }

    void View::drawGrid(QPainter &painter)
    {
        painter.setPen(QColor(60, 60, 60));

        for (int x = 0; x <= gameState_.boardWidth; ++x)
        {
            painter.drawLine(x * CELL_SIZE, 0, x * CELL_SIZE, gameState_.boardHeight * CELL_SIZE);
        }

        for (int y = 0; y <= gameState_.boardHeight; ++y)
        {
            painter.drawLine(0, y * CELL_SIZE, gameState_.boardWidth * CELL_SIZE, y * CELL_SIZE);
        }
    }

    void View::drawSnake(QPainter &painter)
    {
        painter.setBrush(QColor(0, 200, 0));
        painter.setPen(Qt::NoPen);

        for (const auto &segment : gameState_.snakeBody)
        {
            painter.drawRect(segment.getX() * CELL_SIZE,
                             segment.getY() * CELL_SIZE,
                             CELL_SIZE, CELL_SIZE);
        }
    }

    void View::drawFood(QPainter &painter)
    {
        painter.setBrush(QColor(200, 0, 0));
        painter.setPen(Qt::NoPen);

        painter.drawEllipse(gameState_.foodPosition.getX() * CELL_SIZE,
                            gameState_.foodPosition.getY() * CELL_SIZE,
                            CELL_SIZE, CELL_SIZE);
    }

    void View::drawScore(QPainter &painter)
    {
        painter.setPen(QColor(255, 255, 255));
        painter.setFont(QFont("Arial", 14));
        painter.drawText(10, 20, QString("Score: %1").arg(gameState_.score));
    }
}
