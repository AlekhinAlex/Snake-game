#include "../inc/game.hpp"

game::Game::Game() {}

void game::Game::reset()
{
    board_.reset();
    phase_ = PAUSED;
}

void game::Game::update()
{
    if (phase_ == ONGOING)
    {
        board_.update();
        if (board_.checkGameOver())
        {
            phase_ = GAME_OVER;
        }
    }
}

void game::Game::togglePause()
{
    phase_ = (phase_ == ONGOING) ? PAUSED : ONGOING;
}

void game::Game::setSnakeDirection(snake::direction direction)
{
    board_.getSnake().setDirection(direction);
}

game::GameState game::Game::getStateForView() const
{
    GameState st;
    st.snakeBody = board_.getSnake().getBody();
    st.foodPosition = board_.getFood().getPosition();
    st.snakeHead = board_.getSnake().getHead();
    st.score = board_.getScore();
    st.phase = phase_;
    st.boardWidth = board_.getWidth();
    st.boardHeight = board_.getHeight();
    return st;
}
