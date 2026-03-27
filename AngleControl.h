#ifndef ANGLE_CONTROL_H
#define ANGLE_CONTROL_H

#include <Arduino.h>

class AngleControl
{
  public:
    // Constructor
    AngleControl(uint8_t encPin, uint8_t pwmPin, uint8_t dirPin);

    // Setup function
    void begin();

    // ISR handler (must be called inside interrupt)
    void handleEncoder();

    // Input parameters
    void AngleInputs(float ppr, float currentAngle, float kp, float ki, float kd, int minSpeed,float maxangle);

    // Output calculation
    void AngleOutputs(float targetAngle);

    // Get values
    float getCurrentAngle();
    int getPWM();

  private:
    uint8_t _encPin, _pwmPin, _dirPin;

    volatile long _pulseCount = 0;
    volatile int _direction = 1;

    float _PPR;
    float _currentAngle;

    float _Kp, _Ki, _Kd;

    float _error, _prevError, _integral, _derivative;

    float _targetAngle;

    int _minSpeed;
    int _pwm;
    
    float _maxangle;
};

#endif