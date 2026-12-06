
### Assignment 2

#### Files Used:
**TestFiniteFunctions.cxx** : main testing script 

**FiniteFunctions.h, FiniteFunctions.cxx** : given code (modified integrate() to implement Simpson's rule)

**CustomFunctions.h, CustomFunctions.cxx**: implements classes for Normal, Cauchy-Lorentz and Crystal Ball distributions inheriting from FiniteFunction class.

**Makefile** : compiles everything

**Outputs/data/MysteryData20220.txt** : Mystery Data file


#### Running:

Compilation using `make`

Run with:
```
./TestFiniteFunctions
```
User is prompted for choice of function, standard deviation for the metropolis algorithm and number of points sampled.

#### Output: 

**Outputs/png/ChosenFunction.png** : plot of function, mystery data and sampled data

**Terminal output**: Information about Range, Integral, function parameters.
