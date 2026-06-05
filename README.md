# Bouncing Ball Simulation

A real-time 2D rigid body simulation written in C++ using raylib. A ball bounces inside a walled arena under a gravity vector that rotates continuously, visualized by a needle at the center of the screen.

---

## Dependencies

- g++ with C++11 or later
- [raylib](https://www.raylib.com/)

## Build

```
g++ main.cpp -o bounce -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

## Usage

```
./bounce
```

No input required. The window opens immediately.

---

## Details

Position integration uses the Verlet method rather than Euler, which conserves energy better over long runs and handles the rotating gravity cleanly without accumulating drift.

Collision response is impulse-based. For each wall, the component of velocity normal to the surface is reflected and scaled by a restitution coefficient of 0.9, giving a slightly lossy bounce. Penetration is corrected positionally each frame to prevent the ball from tunneling through surfaces.

Gravity rotates at a fixed angular velocity, completing roughly one full revolution every 12 seconds. The yellow needle at the screen center points in the current direction of gravitational pull.

---

## License

MIT
