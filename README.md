

## Arduino LED Reaction Game

A real time reaction game built using an Arduino Uno, multiple LEDs, push buttons, and a passive buzzer.

The system randomly activates one LED and requires the user to press the matching button within a limited reaction window. The game tracks score, increases difficulty dynamically, and provides milestone feedback using tone sequences.

---

## Features

* Random LED target selection
* Edge-detected button press logic
* Score tracking
* Increasing difficulty over time
* Failure detection (wrong input or timeout)
* Milestone celebratory tones every 5 points
* Passive buzzer audio feedback

---

## Concepts Implemented

* State machine architecture
* Non-blocking timing using `millis()`
* Edge detection for button presses
* Hardware abstraction using defined pin constants
* Embedded system event handling
* Dynamic difficulty scaling

---

## Hardware Used

* Arduino Uno
* Breadboard
* 2+ LEDs
* Push buttons
* 220Ω resistors
* Passive buzzer
* Jumper wires

---

## What I Learned

* How digital inputs behave with INPUT_PULLUP
* How to detect state transitions instead of continuous reads
* How to handle button bounce
* How to design real-time logic using millis()
* How hardware behavior affects software design

---

# Architecture Explanation

This project is implemented as a small event-driven state machine. The game transitions through states such as WAIT_RANDOM (random delay before the cue), GO (player reaction window), and GAME_OVER (restart handling). Button presses are handled using edge detection (detecting HIGH → LOW transitions with INPUT_PULLUP) so a single press registers once instead of firing repeatedly while held. Timing is driven by millis() to keep the loop responsive while enforcing reaction windows and random delays.

---

## Hardware Setup

<p align="center">
  <img src="images/top-view.jpeg" width="45%" />
  <img src="images/side-view.jpeg" width="45%" />
</p>
Complete breadboard layout showing dual LED targets and passive buzzer placement.

## Demo

![Gameplay Demo](images/demo.gif)
