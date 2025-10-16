# Daniel Shelley (DSH117) and Jamie Wood's (JWO107) PONG Game
This is a simple PONG game with IR capabilities.

## Expected Runtime
At start of runtime, each player may only view their own paddles on their UCFK4 boards. Paddle positions may be shifted at any time, and must be aligned to the same x-coordinates as the ball in order for it to rebound. The direction of rebounding depends on where the ball hits the paddle. After an amount of losses on either end, the game will finish.

## How to Make
To download the source code, go to the desired installation directory and open the terminal there and use "git clone https://eng-git.canterbury.ac.nz/ence260-2025/Group522.git". Go to the "/Group522" directory, open in terminal, and run "make clean" then "make program" while a UCFK4 is plugged in through your PC's USB ports. This must be done on two separate PCs for each board as it may not compile to both as desired otherwise.

## How to Play
Align both boards such that the IR emitters and receivers face each other. Only one person needs to start the game, which is done by pushing the navigation-switch downwards, which spawns the ball and starts moving it downwards on your side. The ball will rebound off each paddle in a certain horizontal direction depending on which part of the paddle it bounces off. Once one person scores, the scores will be displayed on both boards temporarily and then another person can start the game.

## AI Statement
AI (ChatGPT, GPT-5) was used primarily to identify incorrect implementation, such as variables being incorrectly defined or altered, or logic in "if" or "while" loops causing undesired behaviour. Rewriting the code causing the errors was done on our end as we did not specify how to correct them. No code was generated and copied onto our source files.