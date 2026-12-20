# Lost Bird 

Lost Bird is a simple 2D game developed in **C++** using **OpenGL**, where the player controls a bird and guides it through moving pipes and obstacles to reach the final tree. 

The player must avoid collisions with the pipes while moving the bird through the game. Successfully passing through pipes increases the score, while colliding with an obstacle results in losing the game and restarting. 

## Gameplay 

The game consists of **two levels** with increasing difficulty. 

- **Level 1:** The player navigates the bird through moving pipes while avoiding collisions.
- **Level 2:** The difficulty increases as the pipes move faster.
- Successfully completing both levels allows the bird to reach the final tree and win the game. 

## Controls 

| Key | Action |
|---|---|
| `SPACE` | Start the game |
| `UP` | Move the bird upward |
| `DOWN` | Move the bird downward | 

## Features 

- Moving pipes with different positions and gaps
- Keyboard-controlled bird movement
- Collision detection
- Score tracking
- Two levels with increasing difficulty
- Start, restart, win, and lose game states
- 2D background elements including clouds, sun, and ground
- Audio effects
- Texture loading 

## Technologies 

- C++
- OpenGL
- GLUT / FreeGLUT
- GLEW
- OpenGL Textures 

## Implementation 

The game uses custom OpenGL drawing functions to render the bird, pipes, background, and other game elements. 

### Bird 

The bird is constructed using basic 2D graphical primitives and custom drawing functions, including: 

- Ellipses
- Curves
- Rectangles
- Lines 

Separate functions are used to render the bird's body, head, wing, and tail. 

### Pipes 

Custom functions are used to: 

- Define pipe positions
- Render the pipes
- Move the pipes across the screen
- Detect collisions
- Update the score
- Manage pipe activity 

### Background 

The background is created using basic OpenGL primitives, including circles for clouds and the sun and rectangles for the ground. 

### Texture 

A custom `LoadTexture()` function is used to load an image and create an OpenGL texture. 

### Game Controls and State Management 

Keyboard input is handled using GLUT callbacks for player interaction. 

The game also includes functionality for: 

- Starting the game
- Restarting the game
- Moving the bird
- Tracking the score
- Managing game progression
- Displaying win and lose messages 

### Audio 

The game includes audio playback using `PlaySound()`. 


## Result 

The completed game allows the player to control the bird through moving pipes, avoid collisions, and increase the score by successfully passing obstacles. 

After completing **Level 1**, the game progresses to **Level 2**, where the pipes move at a higher speed and the difficulty increases. 

Successfully completing Level 2 allows the bird to reach the final tree and display a **"You win"** message. A collision with a pipe displays a **"You lost"** message. 

## How to Run 

1. Download or clone the repository.
2. Open the project in Visual Studio.
3. Make sure the required libraries are installed and configured.
4. Build and run the project.

## Demo 

[View Demo](https://drive.google.com/file/d/1rtrKheXX01Qs-vdCoZq2K2sHmPRRFkyu/view?usp=sharing)