# Daniel Shelley and Jamie Wood's PONG GAME
This is a simple PONG game with IR capabilities.

## Expected Runtime
At start of runtime, each player may only view their own paddles on their UCFK4 boards. Paddle positions may be shifted at any time, and must be aligned to the same x-coordinates as the ball in order for it to rebound. The direction of rebounding depends on where the ball hits the paddle. After an amount of losses, the game will end.

## How to Make
Go to "/Group522" directory, open in terminal, and run "make clean" then "make program" while a UCFK4 is plugged in through your PC's USB ports. This must be done on two separate PCs for both boards as it may not compile to both as desired.