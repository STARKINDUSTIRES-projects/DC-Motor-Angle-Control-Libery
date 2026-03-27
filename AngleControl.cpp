#include "Arduino.h"
#include "AngleControl.h"

AngleControl::AngleControl(uint8_t encPin, uint8_t pwmPin, uint8_t dirPin)
{
  _encPin = encPin;
  _pwmPin = pwmPin;
  _dirPin = dirPin;
}

void AngleControl::begin()
{
  pinMode(_encPin, INPUT);
  pinMode(_pwmPin, OUTPUT);
  pinMode(_dirPin, OUTPUT);
}

void AngleControl::handleEncoder()
{
  _pulseCount += _direction;
}

// -------- INPUT PARAMETERS --------
void AngleControl::AngleInputs(float ppr, float currentAngle, float kp, float ki, float kd, int minSpeed, float maxangle)
{
  _PPR = ppr;
  _currentAngle = currentAngle;

  _Kp = kp;
  _Ki = ki;
  _Kd = kd;

  _minSpeed = minSpeed;

  _maxangle = maxangle;
}

// -------- OUTPUT FUNCTION --------
void AngleControl::AngleOutputs(float targetAngle)
{
  _targetAngle = constrain(targetAngle, 0, _maxangle);


  // Calculate current position
  _currentAngle = (_pulseCount * 360.0) / _PPR;

  // PID
  _error = _targetAngle - _currentAngle;
  _integral += _error;
  _derivative = _error - _prevError;

  float output = _Kp * _error + _Ki * _integral + _Kd * _derivative;
  _prevError = _error;

  _pwm = abs(output);
  _pwm = constrain(_pwm, 0, 255);

  if (_pwm<_minSpeed && abs(output) > 1)
    _pwm = _minSpeed;

  // Direction control
  if (_targetAngle >= _currentAngle)
  {
    digitalWrite(_dirPin, LOW);
    _direction = +1;
  }
  else
  {
    digitalWrite(_dirPin, HIGH);
    _direction = -1;
  }

  analogWrite(_pwmPin, _pwm);
}

// -------- GETTERS --------
float AngleControl::getCurrentAngle()
{
  return _currentAngle;
}

int AngleControl::getPWM()
{
  return _pwm;
}