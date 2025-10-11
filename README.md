# Snake Game

A classic Snake game implementation using Qt and C++, following the Model-View-Controller (MVC) architectural pattern.

## Project Structure

The project is organized into three main components:

### Models
- Contains the game logic and data structures
- Key classes:
  - `Game`: Main game logic
  - `Board`: Game board management
  - `Snake`: Snake movement and growth
  - `Food`: Food generation and placement
  - `Position`: 2D position handling
  - `GameState`: Data transfer object for game state

### Views
- Handles the game's visual representation
- Uses Qt's `QWidget` for rendering
- Displays:
  - Snake
  - Food
  - Grid
  - Score

### Controllers
- Manages game flow and user input
- Connects Models and Views
- Handles:
  - Keyboard input
  - Game timer
  - State updates

## Building the Project

### Prerequisites
- C++17 compatible compiler
- CMake 3.16 or higher
- Qt6 (or Qt5)

### Build Steps
```bash
# Clone the repository
git clone https://github.com/AlekhinAlex/Snake-game.git
cd Snake-game

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build .
```

### Running the Game
```bash
# From the build directory
./SnakeGame.app/Contents/MacOS/SnakeGame
# Or
open ./SnakeGame.app
```

## Game Controls
- Arrow keys or WASD: Control snake direction
- Space: Start/Pause game
- R: Restart game

## Project Features
- Modern C++ implementation (C++17)
- MVC architecture for clean code organization
- Qt-based GUI
- Modular design with separate libraries for Models, Views, and Controllers

## Dependencies
- Qt6 Widgets (or Qt5)
- CMake build system