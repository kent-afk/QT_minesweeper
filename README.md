# Minesweeper
<img width="306" height="527" alt="image" src="https://github.com/user-attachments/assets/1b1b99c2-d5f4-4b40-af9a-fb5038636ac0" />


## Installation

To install and run the Minesweeper application, follow these steps:

1. Clone the repository:
```
git clone https://github.com/your-username/minesweeper.git
```
2. Navigate to the project directory:
```
cd minesweeper
```
3. Build the project using qmake build.
4. Run the executable to start the Minesweeper game.

## Usage

The Minesweeper game provides the following features:

- **New Game**: Start a new game with customizable settings (rows, columns, mines).
- **Save Game**: Save the current game state to a file.
- **Load Game**: Load a previously saved game from a file.
- **Quick Save**: Quickly save the current game state to a default location.
- **Quick Load**: Quickly load the last saved game from the default location.
- **Debug Mode**: (Optional) Enables a "Peek" feature to temporarily show the location of mines.

To play the game, left-click on a cell to reveal it. If the cell contains a mine, the game is over. If the cell is empty, it will display the number of adjacent mines. Right-click on a cell to place or remove a flag.

The goal is to reveal all non-mine cells without detonating any mines.

## Contributing

If you would like to contribute to the Minesweeper project, please follow these steps:

1. Fork the repository.
2. Create a new branch for your feature or bug fix.
3. Implement your changes and ensure that all tests pass.
4. Submit a pull request with a detailed description of your changes.

## Testing

The Minesweeper project includes a comprehensive test suite using the Google Test framework. To run the tests, follow these steps:

1. Ensure that you have Google Test installed on your system.
2. Build the project with the test target enabled.
3. Run the test executable to execute the test suite.

The test suite covers various aspects of the game logic, including board initialization, mine placement, cell revealing, and game result handling.
