# PowerStep

Piezoelectric energy harvesting from walking. Built this in 2017-2018 to explore whether footsteps could generate useful amounts of electricity.

## What It Does

An insole packed with 10 piezoelectric discs converts the mechanical energy of each footstep into electrical energy. A bridge rectifier array feeds into an LTC3588 energy harvesting chip, which trickle-charges a supercapacitor.

The Arduino-based monitor tracks voltage, counts steps, estimates harvested energy, and displays everything on a small OLED screen.

## The Honest Math

The numbers are humbling. Each step from 10 parallel piezos generates roughly 1 millijoule. An iPhone 8 battery holds about 25,000 Joules. That means:

- **25,000,000 steps** to fully charge an iPhone 8
- At 10,000 steps/day, that's **6.8 years of walking**
- A wall charger does the same job in about 2 hours

This is the whole point of the project. Energy is real work. When you earn it with your feet, you start to appreciate what the grid does for you.

## What Actually Works

Charging a phone is basically impossible. But there are things that piezo harvesting CAN power:

- **BLE beacons** (~10mW) - Step tracking without batteries
- **Small LEDs** (~20mW) - Shoe lights, safety indicators
- **Low-power sensors** - Temperature, humidity logging

The BLE beacon is the practical application. Walk to power your own step counter. No batteries, no WiFi needed. Useful in places where reliable power is hard to come by.

## The Competition

The most fun part was the efficiency tracker. Students compete to see who has the "most powerful walk" over a 30-second window.

The physics formula `E = 0.5 * C * V^2` measures real Joules harvested into a capacitor. Turns out cadence beats force every time - light fast steps harvest more than heavy slow ones because piezos generate a voltage spike on every impact, regardless of how hard you stomp.

Students then "spend" their harvested energy in the Energy Shop:
- 1 mJ buys one text message
- 10 mJ buys one minute of music
- 100 mJ buys one minute of video

Makes the connection between physical effort and the digital services we use without thinking about it.

## Project Structure

```
monitor/           Arduino Nano energy monitor
  monitor.ino      Step counting, voltage tracking, OLED display

efficiency_test/   Competition mode
  efficiency_test.ino   30-second harvest test with Energy Shop

ble_beacon/        BLE step counter beacon
  ble_beacon.ino   Broadcasts step count over Bluetooth Low Energy

energy_calc.py     Walking for Watts calculator (Python 2.7+)
parts_list.txt     Components and costs
wiring.txt         Pin layouts and circuit connections
build_guide.txt    Step-by-step insole construction
```

## Hardware

- Arduino Nano (monitor + efficiency test)
- Arduino Nano 33 BLE (beacon version)
- 10x 27mm piezoelectric discs per insole
- 10x bridge rectifiers (DB107 or discrete 1N4148)
- LTC3588-1 energy harvesting IC
- 5.5V 1F supercapacitor
- SSD1306 128x64 OLED display (I2C)
- EVA foam, thin cardboard, hookup wire

Total cost per insole + monitor: ~$28-31

## Motivation

Started thinking about this in the context of areas with difficult power infrastructure - rural communities, developing regions, places where even small amounts of harvested energy could be meaningful for low-power applications like environmental sensors or health monitors.

The educational angle grew naturally. Kids immediately understand "walk to make electricity" and the reality check ("it takes HOW many steps?!") leads to genuine conversations about energy, infrastructure, and what we take for granted.

## Lessons Learned

1. Piezo energy harvesting at the insole scale is real but tiny
2. The LTC3588 makes a huge difference vs. raw rectifier output
3. Supercaps are better than batteries for this application (infinite charge cycles, no degradation)
4. Students consistently discover cadence > force on their own
5. The iPhone comparison is the most effective teaching moment
6. Building the insole is a great hands-on electronics project
7. BLE beacons are the realistic application, not phone charging
