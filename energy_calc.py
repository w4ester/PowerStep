"""
PowerStep Energy Calculator

The "Walking for Watts" math that puts energy
harvesting in perspective.

Usage:
    python energy_calc.py
    python energy_calc.py --steps 5000
"""

import argparse


ENERGY_PER_STEP_J = 0.001      # ~1 millijoule per step
IPHONE8_BATTERY_J = 25000.0    # 1821 mAh * 3.8V * 3600
AVG_STEPS_PER_MINUTE = 120


def steps_to_joules(steps):
    return steps * ENERGY_PER_STEP_J


def joules_to_steps(joules):
    return joules / ENERGY_PER_STEP_J


def print_report(steps):
    energy_j = steps_to_joules(steps)
    energy_mj = energy_j * 1000
    minutes = steps / AVG_STEPS_PER_MINUTE

    print()
    print("=" * 50)
    print("  WALKING FOR WATTS - Energy Report")
    print("=" * 50)
    print()
    print("  Steps taken:     {:,}".format(steps))
    print("  Walking time:    {:.1f} minutes".format(minutes))
    print()
    print("  ENERGY HARVESTED")
    print("  Total:           {:.1f} mJ ({:.4f} J)".format(energy_mj, energy_j))
    print()

    iphone_steps = joules_to_steps(IPHONE8_BATTERY_J)
    print("  REALITY CHECK")
    print("  Steps to charge iPhone 8:  {:,.0f}".format(iphone_steps))
    print("  At 10K steps/day:          {:.0f} days".format(iphone_steps / 10000))
    print("=" * 50)


def main():
    parser = argparse.ArgumentParser(description='Walking for Watts')
    parser.add_argument('--steps', type=int, default=1000)
    args = parser.parse_args()
    print_report(args.steps)


if __name__ == '__main__':
    main()
