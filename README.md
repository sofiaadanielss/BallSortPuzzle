1. Data Structure Definition (Logical Design)
Two main structures were defined in logical.h:

Ball: Represents a node in the stack, with a color attribute and a next pointer.

Tube: Represents a complete stack. It contains a pointer to the top element and a size counter.

This structure allows each tube to be modeled as an independent stack, where balls can be inserted (push) or removed (pop) according to the game's rules.

2. Implementation of Stack Functions (Logic Core)
Basic functions were developed to manipulate the stacks:

push(Tube*, Ball*): Inserts a ball at the top of a tube.

pop(Tube*): Extracts and returns the top ball from a tube.

color_match(destiny, source): Checks if a ball can be moved from one tube to another (same colors or the destination tube is empty).

move_ball(source, destiny): Combines pop and push to perform a valid move.

check_tube and win_game: Check if a tube is complete with balls of the same color and if the game has been won.

3. Game Initialization (Data Preparation)
Before the game starts:

18 balls are generated randomly (6 red, 6 green, 6 blue).

3 tubes are filled with 6 balls each, and a fourth tube is left empty to allow for moves.

This is done using the create_balls() and fill_stack() functions.

4. Graphical Interface Design (Raylib)
In main.cpp, the Raylib library was used to draw and control the game screens:

Start Screen: Displays the title and a button to begin.

Game Screen:

Draws the tubes and balls.

Detects user clicks to select tubes.

Calls the stack functions to move balls.

Checks for win conditions and changes the screen when necessary.

End Screen: Displays a thank you message and the number of moves made.

5. State Control (Screen-Based Methodology)
A state system was implemented using a GameScreen enum to manage three phases:

START_SCREEN
GAMEPLAY
ENDING

This allows for a clear division of the game's stages and manages the transitions between them without mixing the logic for each screen.

6. Integration and Validation
Finally, the logic was integrated with the graphical interface:

When one tube is selected and then another, move_ball() is called to verify and execute the move.

A move counter (move_count) is updated.

win_game() is called after each move to check if the player has won.



