#include <iostream>
#include <string>
#include <vector>
#include "CustomFunctions.h"
#include <filesystem> //To check extensions in a nice way


// ========== Normal function ==============

Normal::Normal() : FiniteFunction(), sigma(1.0), mean(0.0) {
    
    checkPath("NormalFunction");
}

void Normal::printInfo() {
    FiniteFunction::printInfo();  // Prints range, integral, and function name

    std::cout << "mean: " << mean << '\n'
              << "sigma: " << sigma << '\n';
}

double Normal::callFunction(double x){

}

// ================ Cauchy Lorentz function ==============

CauchyLorentz::CauchyLorentz() : FiniteFunction(), gamma(1.0), x0(0.0){

    checkPath("CauchyLorentzFunction");

}

void CauchyLorentz::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "x0: " << x0 << '\n'
              << "gamma: " << gamma << '\n';
}

double CauchyLorentz::callFunction(double x){

}

// =============== Crystal Ball Function ==============

CrystalBall::CrystalBall() : FiniteFunction(), alpha(1.0), n_param(2.0){

    checkPath("CrystalBallFunction");

}

void CrystalBall::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "alpha: " << alpha << '\n'
              << "n: " << n_param << '\n';
}

double CrystalBall::callFunction(double x){

}

    