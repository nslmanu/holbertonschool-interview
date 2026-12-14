#!/usr/bin/python3
"""Rain module: computes the amount of rainwater retained between walls"""


def rain(walls):
    """Calculates how many square units of water are retained.

    walls: list of non-negative integers (heights of walls of width 1)
    Return: total amount of rainwater retained (0 if the list is empty)
    """
    if not walls:
        return 0
    left, right = 0, len(walls) - 1     # deux pointeurs aux extremites
    left_max, right_max = 0, 0          # plus haut mur vu de chaque cote
    water = 0
    while left < right:
        if walls[left] < walls[right]:  # le cote gauche est le plus bas
            if walls[left] >= left_max:
                left_max = walls[left]  # nouveau mur : il ne retient rien
            else:
                water += left_max - walls[left]  # eau au-dessus de la case
            left += 1
        else:                           # le cote droit est le plus bas
            if walls[right] >= right_max:
                right_max = walls[right]
            else:
                water += right_max - walls[right]
            right -= 1
    return water
