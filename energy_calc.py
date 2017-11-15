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
SOLAR_PANEL_W = 0.5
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


def energy_comparison(joules):
    results = {}
    results['usb_seconds'] = joules / USB_CHARGER_W
    results['solar_seconds'] = joules / SOLAR_PANEL_W
    results['led_seconds'] = joules / LED_POWER_W
    results['ble_seconds'] = joules / BLE_BEACON_POWER_W
    results['iphone_pct'] = (joules / IPHONE8_BATTERY_J) * 100.0
    return results


def print_report(steps):
    energy_j = steps_to_joules(steps)
    energy_mj = energy_j * 1000
    time = walking_time(steps)
    comp = energy_comparison(energy_j)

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
    print("  LED (20mW):      {:.1f} seconds".format(comp['led_seconds']))
    print("  BLE beacon:      {:.1f} seconds".format(comp['ble_seconds']))
    print("  iPhone 8:        {:.8f}% charged".format(comp['iphone_pct']))
    print()
    print("  REALITY CHECK")
    print("  -------------")

    iphone_steps = joules_to_steps(IPHONE8_BATTERY_J)
    iphone_time = walking_time(iphone_steps)

    print("  Steps to charge iPhone 8:  {:,.0f}".format(iphone_steps))
    print("  Walking time needed:       {:.0f} days nonstop".format(iphone_time['days']))
    print("  At 10K steps/day:          {:.0f} days".format(iphone_steps / AVG_STEPS_PER_DAY))
    print()
    print("  A USB charger does the same work in {:.1f} seconds.".format(comp['usb_seconds']))
    print("  A small solar panel:       {:.1f} seconds.".format(comp['solar_seconds']))
    print()

    print("  BUT HERE'S WHAT WORKS")
    print("  ---------------------")
    print("  Charging a phone? No.")
    print("  Powering a BLE beacon from walking? YES.")
    ble_steps = joules_to_steps(BLE_BEACON_POWER_W * 3600)
    print("  Steps for 1 hour of BLE:   {:,.0f}".format(ble_steps))
    print("  That's {:.0f} minutes of walking.".format(walking_time(ble_steps)['minutes']))
    print("=" * 50)
    print()


def interactive_mode():
    print()
    print("WALKING FOR WATTS - Interactive Mode")
    print("====================================")
    print()
    print("Enter step counts to see energy calculations.")
    print("Type 'quit' to exit.")
    print()

    while True:
        try:
            raw = input("Steps > ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            break

        if raw.lower() in ('quit', 'exit', 'q'):
            break

        try:
            steps = int(raw.replace(',', ''))
            if steps < 0:
                print("Steps can't be negative!")
                continue
            print_report(steps)
        except ValueError:
            print("Enter a number (like 5000 or 10,000)")


def main():
    parser = argparse.ArgumentParser(
        description='PowerStep Energy Calculator - Walking for Watts')
    parser.add_argument('--steps', type=int, default=None,
                        help='Number of steps to calculate')
    parser.add_argument('--interactive', action='store_true',
                        help='Interactive mode for classroom use')

    args = parser.parse_args()

    if args.interactive:
        interactive_mode()
    elif args.steps is not None:
        print_report(args.steps)
    else:
        print_report(1000)


if __name__ == '__main__':
    main()
