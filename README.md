# DC Motor Angle Control Using PID and Encoder Feedback

## Overview

This project implements a closed-loop DC motor angle control system using an incremental encoder and a PID (Proportional–Integral–Derivative) controller.

The system controls the angular position of a DC motor by continuously monitoring encoder feedback, calculating the position error, and adjusting the motor's PWM output and direction accordingly.

The primary objective is to achieve accurate angular positioning with real-time feedback and minimal positioning error.

## Key Features

- Closed-loop DC motor position control.
- Encoder-based angular position measurement.
- PID-based position error correction.
- PWM-based motor speed control.
- Direction control based on target position.
- Configurable PID parameters (Kp, Ki, Kd).
- Adjustable minimum motor speed.
- Configurable encoder PPR.
- Configurable maximum angular position.
- Modular C++ implementation using an Arduino class.

## Hardware Requirements

- Arduino-compatible microcontroller.
- DC geared motor.
- Incremental rotary encoder.
- Motor driver module (PWM and DIR control).
- External motor power supply.
- Connecting wires.

## Software Requirements

- Arduino IDE
- C++ (Arduino Framework)
- Custom `AngleControl` library

## Working Principle

The system operates using a closed-loop feedback mechanism.

1. **Encoder Feedback:** The encoder generates pulses corresponding to motor rotation.
2. **Position Calculation:** The controller converts encoder pulse counts into angular position using the configured PPR value.
3. **Error Calculation:** The difference between the target angle and current angle is calculated.
4. **PID Processing:** The PID controller calculates the required motor control output.
5. **Motor Control:** PWM determines motor speed, while the direction pin determines the rotation direction.
6. **Continuous Feedback:** The process repeats to bring the motor towards the desired angular position.

### Control System Architecture


       Target Angle
            |
            v
      Error Calculation
            |
            v
       PID Controller
            |
            v
      PWM + Direction
            |
            v
        Motor Driver
            |
            v
         DC Motor
            |
            v
      Rotary Encoder
            |
            v
      Position Feedback
            |
            +----------> Feedback Loop

## PID Controller

The controller uses the following PID equation:

Output = Kp * Error + Ki * Integral + Kd * Derivative


Where:

- **Kp:** Proportional gain – responds to the present position error.
- **Ki:** Integral gain – accumulates previous errors.
- **Kd:** Derivative gain – responds to changes in error.

The calculated PID output is converted into a PWM command ranging from 0 to 255.

## Angular Position Calculation

The motor's angular position is calculated from encoder pulse counts:

Current Angle = (Pulse Count × 360) / PPR


Where:
- Pulse Count = Accumulated encoder pulses.
- PPR = Configured encoder pulses per revolution.

## Usage Example

#include "AngleControl.h"

// Pin configuration
#define ENCODER_PIN 2
#define MOTOR_PWM    9
#define MOTOR_DIR    8

// Create AngleControl object
AngleControl motor(ENCODER_PIN, MOTOR_PWM, MOTOR_DIR);

// Encoder and PID configuration
const float PPR = 232.0;
const float KP = 3.0;
const float KI = 0.0;
const float KD = 0.5;

const int MIN_SPEED = 50;
const float MAX_ANGLE = 180.0;

void encoderISR()
{
    motor.handleEncoder();
}

void setup()
{
    Serial.begin(115200);

    motor.begin();

    // Attach encoder interrupt
    attachInterrupt(
        digitalPinToInterrupt(ENCODER_PIN),
        encoderISR,
        RISING
    );

    // Configure PID parameters
    motor.AngleInputs(
        PPR,
        0.0,
        KP,
        KI,
        KD,
        MIN_SPEED,
        MAX_ANGLE
    );

    Serial.println("DC Motor Angle Control Started");
}

void loop()
{
    // Set desired motor angle
    float targetAngle = 90.0;

    // Calculate PID output and control motor
    motor.AngleOutputs(targetAngle);

    // Monitor motor position
    Serial.print("Current Angle: ");
    Serial.print(motor.getCurrentAngle());

    Serial.print(" | PWM: ");
    Serial.println(motor.getPWM());

    delay(20);
}


## Project Structure


DC-Motor-Angle-Control/
│
├── AngleControl.h
├── AngleControl.cpp
└── README.md

## Configuration Parameters

The `AngleInputs()` function is used to configure the controller.

| Parameter | Description |
|---|---|
| PPR | Encoder pulses per revolution |
| Current Angle | Initial/current angle input |
| Kp | Proportional gain |
| Ki | Integral gain |
| Kd | Derivative gain |
| Min Speed | Minimum PWM threshold |
| Max Angle | Maximum permitted target angle |

The `AngleOutputs(targetAngle)` function calculates the control output and updates the motor PWM and direction.

## Future Improvements

- Implement encoder reading using hardware interrupts.
- Add encoder resolution and quadrature decoding support.
- Implement PID anti-windup.
- Add a configurable position tolerance and motor stopping condition.
- Implement PWM ramping for smoother movement.
- Add serial monitoring for real-time angle, error, and PWM values.
- Extend the system for multi-axis robotic joint control.

## Applications

- Robotic arm joint positioning.
- Robotic actuator control.
- Automated positioning systems.
- Embedded motion control applications.
- Educational PID control experiments.

## Author

**Tamil Arasan B.**

Electronic Instrumentation and Control Engineering

Interested in Embedded Systems, Robotics, Motor Control, and Automation.

---

*This project is part of my hands-on exploration of embedded motor control, encoder feedback systems, and closed-loop control engineering.*
