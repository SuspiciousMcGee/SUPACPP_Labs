#include <iostream>
#include <string>
#include <vector>
#include "CustomFunctions.h"
#include <filesystem> //To check extensions in a nice way


void Normal::printInfo() {
    FiniteFunction::printInfo();  // Prints range, integral, and function name

    std::cout << "mean: " << mean << '\n'
              << "sigma: " << sigma << '\n';
}

void CauchyLorentz::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "x0: " << x0 << '\n'
              << "gamma: " << gamma << '\n';
}

void CrystalBall::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "alpha: " << alpha << '\n'
              << "n: " << n_param << '\n';
}


double Normal::callFunction(double x){

}

double CauchyLorentz::callFunction(double x){

}

double CrystalBall::callFunction(double x){

}

    