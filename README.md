# PowerStep

Piezoelectric energy harvesting from walking.

## What It Does

An insole packed with 10 piezoelectric discs converts footstep energy into electricity. A bridge rectifier array feeds into an LTC3588 energy harvesting chip, which trickle-charges a supercapacitor.

## The Math

Each step generates roughly 1 millijoule. An iPhone 8 battery holds about 25,000 Joules. That means 25 million steps to charge a phone.

## Project Structure

```
monitor/           Arduino Nano energy monitor
efficiency_test/   Competition mode
ble_beacon/        BLE step counter beacon
energy_calc.py     Walking for Watts calculator
```
