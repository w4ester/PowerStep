"""
PowerStep Energy Calculator

The "Walking for Watts" math that puts energy
harvesting in perspective.

Usage:
    python energy_calc.py
    python energy_calc.py --steps 5000
    python energy_calc.py --interactive
"""

import argparse


ENERGY_PER_STEP_J = 0.001
IPHONE8_BATTERY_J = 25000.0
LED_POWER_W = 0.020
BLE_BEACON_POWER_W = 0.010
USB_CHARGER_W = 5.0
AVG_STEPS_PER_MINUTE = 120
AVG_STEPS_PER_DAY = 10000


def steps_to_joules(steps):
    return steps * ENERGY_PER_STEP_J


def joules_to_steps(joules):
    if ENERGY_PER_STEP_J <= 0:
        return float('inf')
    return joules / ENERGY_PER_STEP_J


def walking_time(steps, cadence=AVG_STEPS_PER_MINUTE):
    minutes = steps / cadence
    hours = minutes / 60
    days = hours / 24
    return {'minutes': minutes, 'hours': hours, 'days': days}


def print_report(steps):
    energy_j = steps_to_joules(steps)
    energy_mj = energy_j * 1000
    time = walking_time(steps)

    print()
    print("=" * 50)
    print("  WALKING FOR WATTS - Energy Report")
    print("=" * 50)
    print()
    print("  Steps taken:     {:,}".format(steps))
    print("  Walking time:    {:.1f} minutes ({:.1f} hours)".format(
        time['minutes'], time['hours']))
    print()
    print("  ENERGY HARVESTED")
    print("  ----------------")
    print("  Total:           {:.1f} mJ ({:.4f} J)".format(energy_mj, energy_j))
    print()
    print("  WHAT CAN IT POWER?")
    print("  ------------------")
    print("  LED (20mW):      {:.1f} seconds".format(energy_j / LED_POWER_W))
    print("  BLE beacon:      {:.1f} seconds".format(energy_j / BLE_BEACON_POWER_W))
    iphone_pct = (energy_j / IPHONE8_BATTERY_J) * 100.0
    print("  iPhone 8:        {:.8f}% charged".format(iphone_pct))
    print()

    iphone_steps = joules_to_steps(IPHONE8_BATTERY_J)
    iphone_time = walking_time(iphone_steps)
    print("  REALITY CHECK")
    print("  -------------")
    print("  Steps to charge iPhone 8:  {:,.0f}".format(iphone_steps))
    print("  Walking time needed:       {:.0f} days nonstop".format(iphone_time['days']))
    print("  At 10K steps/day:          {:.0f} days".format(iphone_steps / AVG_STEPS_PER_DAY))
    print()

    usb_seconds = energy_j / USB_CHARGER_W
    print("  A USB charger does the same work in {:.1f} seconds.".format(usb_seconds))
    print("=" * 50)


def main():
    parser = argparse.ArgumentParser(description='Walking for Watts')
    parser.add_argument('--steps', type=int, default=None)
    parser.add_argument('--interactive', action='store_true')

    args = parser.parse_args()

    if args.steps is not None:
        print_report(args.steps)
    else:
        print_report(1000)


if __name__ == '__main__':
    main()
