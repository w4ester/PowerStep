"""
PowerStep Energy Calculator

The "Walking for Watts" math that puts energy harvesting
in perspective. Students calculate how many steps it takes
to charge their phone, then compare to what a solar panel
or wall outlet delivers.

The punchline: 25 million steps for an iPhone 8.
The lesson: energy is real work.

Usage:
    python energy_calc.py
    python energy_calc.py --steps 5000
    python energy_calc.py --interactive
"""

import argparse


# Energy constants
ENERGY_PER_STEP_J = 0.001      # ~1 millijoule from 10 parallel piezos
IPHONE8_BATTERY_J = 25000.0    # 1821 mAh * 3.8V * 3600 s/hr
LED_POWER_W = 0.020            # 20mW white LED
BLE_BEACON_POWER_W = 0.010     # ~10mW BLE broadcast
USB_CHARGER_W = 5.0            # Typical 5W USB charger
SOLAR_PANEL_W = 0.5            # Small 0.5W hobby panel

# Walking estimates
AVG_STEPS_PER_MINUTE = 120     # Normal walking cadence
AVG_STEPS_PER_DAY = 10000      # WHO recommendation


def steps_to_joules(steps):
    """Convert step count to energy in Joules."""
    return steps * ENERGY_PER_STEP_J


def joules_to_steps(joules):
    """How many steps to harvest this much energy."""
    if ENERGY_PER_STEP_J <= 0:
        return float('inf')
    return joules / ENERGY_PER_STEP_J


def walking_time(steps, cadence=AVG_STEPS_PER_MINUTE):
    """How long to walk this many steps."""
    minutes = steps / cadence
    hours = minutes / 60
    days = hours / 24
    return {
        'minutes': minutes,
        'hours': hours,
        'days': days,
    }


def energy_comparison(joules):
    """Compare harvested energy to common power sources."""
    results = {}

    # How long would a USB charger take to deliver this much energy?
    results['usb_seconds'] = joules / USB_CHARGER_W

    # How long for a small solar panel?
    results['solar_seconds'] = joules / SOLAR_PANEL_W

    # What can this energy actually power?
    results['led_seconds'] = joules / LED_POWER_W
    results['ble_seconds'] = joules / BLE_BEACON_POWER_W

    # iPhone charge percentage
    results['iphone_pct'] = (joules / IPHONE8_BATTERY_J) * 100.0

    return results


def print_report(steps):
    """Print full energy report for given step count."""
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
    print("  Walking time needed:       {:.0f} days nonstop".format(
        iphone_time['days']))
    print("  At 10K steps/day:          {:.0f} days".format(
        iphone_steps / AVG_STEPS_PER_DAY))
    print()
    print("  A USB charger does the same work in {:.1f} seconds.".format(
        comp['usb_seconds']))
    print("  A small solar panel:       {:.1f} seconds.".format(
        comp['solar_seconds']))
    print()
    print("  LESSON")
    print("  ------")
    print("  Energy is real work. When you earn it with your")
    print("  feet, you think twice about wasting it. The grid")
    print("  and the sun are incredible - we just take them")
    print("  for granted.")
    print()

    # Practical use case
    print("  BUT HERE'S WHAT WORKS")
    print("  ---------------------")
    print("  Charging a phone? No.")
    print("  Powering a BLE beacon from walking? YES.")
    ble_steps = joules_to_steps(BLE_BEACON_POWER_W * 3600)  # 1 hour of BLE
    print("  Steps for 1 hour of BLE:   {:,.0f}".format(ble_steps))
    print("  That's {:.0f} minutes of walking.".format(
        walking_time(ble_steps)['minutes']))
    print("  Step tracking without batteries or WiFi.")
    print("  Real application for places without reliable power.")
    print("=" * 50)
    print()


def interactive_mode():
    """Let students explore different scenarios."""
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
        # Default: show report for a typical walking session
        print_report(1000)


if __name__ == '__main__':
    main()
