# Tank Gameplay Systems (Unreal Engine, C++)

## Overview
This project implements core gameplay systems in Unreal Engine using C++, including player control, enemy behaviour, and basic AI movement.

It focuses on building modular and extensible systems that support interactive combat scenarios.

---

## Features

- Player-controlled tank with responsive input handling
- Modular enemy movement system (looping & reversing behaviours)
- Waypoint-based navigation for AI movement
- Combat system with targeting and shooting logic

---

## Systems Implemented

### Player System
- Handles tank movement and firing logic
- Processes player input and translates it into gameplay actions

### Enemy Behaviour System
- Modular enemy movement patterns:
  - Looping movement
  - Reversing movement
- Designed for extensibility with additional behaviours

### Combat System
- Shooting system for both player and enemy actors
- Range-based engagement logic

---

## Technical Highlights

- Separation of player and enemy logic into distinct classes
- Use of inheritance for different enemy behaviours
- AI decision-making based on distance-based engagement logic
- Designed systems with extensibility in mind, allowing new enemy behaviours to be added with minimal changes to existing code

---

## Learnings

This project helped establish a strong foundation in:
- Unreal Engine C++ architecture
- Gameplay system design
- Structuring code for extensibility

---

## Future Improvements

- Implement defensive mechanics (e.g. shields system)
- Expand enemy spawning to support runtime generation
- Introduce structured debugging and logging systems

---

## Technologies

- Unreal Engine 5
- C++
- Object-Oriented Programming (OOP)
