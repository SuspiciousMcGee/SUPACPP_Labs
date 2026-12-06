#include <iostream>
#include <string>
#include <vector>
#include "CustomFunctions.h"
#include <filesystem> //To check extensions in a nice way
#include <numbers>
#include <cmath>
#include <stdexcept>
#include <random>
// ========== Normal function ==============

Normal::Normal() : FiniteFunction(), sigma(1.0), mean(0.0) {
    
    checkPath("NormalFunction");
}

void Normal::setMean(double m){
    mean = m;
}
void Normal::setSigma(double s){
    if (s <= 0.0) {
        throw std::invalid_argument("Sigma must be positive.");
    }
    sigma = s;
}


void Normal::printInfo() {

    std::cout << "==== Normal Function Info : ====" << std::endl;
    std::cout << "Range: [" << rangeMin() << ", " << rangeMax() << "]\n"
              << "Integral: " << integral(1000) << '\n'
              << "mean: " << mean << '\n'
              << "sigma: " << sigma << '\n';
}

double Normal::callFunction(double x){

    const double pi = std::numbers::pi;
    const double xms = (x - mean)/sigma; 

    return std::exp(-0.5*xms*xms)/(sigma * sqrt(2 * pi));

}

// ================ Cauchy Lorentz function ==============

CauchyLorentz::CauchyLorentz() : FiniteFunction(), gamma(1.0), x0(0.0){

    checkPath("CauchyLorentzFunction");

}

void CauchyLorentz::setGamma(double g){
    if (g <= 0.0) {
        throw std::invalid_argument("Gamma must be positive.");
    }
    gamma = g;
}

void CauchyLorentz::setX0(double xval){
    x0 = xval;
}

void CauchyLorentz::printInfo() {

     std::cout << "==== Cauchy Lorentz Function Info : ====" << std::endl;

    std::cout << "Range: [" << rangeMin() << ", " << rangeMax() << "]\n"
              << "Integral: " << integral(1000) << '\n' 
              << "x0: " << x0 << '\n'
              << "gamma: " << gamma << '\n';
}

double CauchyLorentz::callFunction(double x) {
    const double z = (x - x0) / gamma;
    return 1.0 / (std::numbers::pi * gamma * (1.0 + z * z));
}
// =============== Crystal Ball Function ==============

CrystalBall::CrystalBall() : FiniteFunction(), alpha(1.0), n_param(2.0){

    checkPath("CrystalBallFunction");

}
void CrystalBall::setMean(double m){
    mean = m;
}
void CrystalBall::setSigma(double s){
    if (s <= 0.0) {
        throw std::invalid_argument("Sigma must be positive.");
    }
    sigma = s;
}

void CrystalBall::setAlpha(double a){
    if (a <= 0.0) {
        throw std::invalid_argument("Alpha must be positive.");
    }
    alpha = a;
}

void CrystalBall::setNparam(double n){
    if (n <= 1.0) {
        throw std::invalid_argument("N must be larger than 1.");
    }
    n_param = n;
}


void CrystalBall::printInfo() {

    std::cout << "==== Crystal Ball Function Info : ====" << std::endl;


    const double abs_alpha = std::abs(alpha);
    

    const double A = std::pow(n_param / abs_alpha, n_param)
                   * std::exp(-0.5 * abs_alpha * abs_alpha);

    const double B = n_param / abs_alpha - abs_alpha;

    const double C = (n_param / abs_alpha)
                   * (1.0 / (n_param - 1.0))
                   * std::exp(-0.5 * abs_alpha * abs_alpha);

    const double D = sqrt(std::numbers::pi / 2.0)
                   * (1.0 + std::erf(abs_alpha / sqrt(2.0)));

    const double N = 1.0 / (sigma * (C + D));


    std::cout << "Range: [" << rangeMin() << ", " << rangeMax() << "]\n"
              << "Integral: " << integral(1000) << '\n'
              << "alpha: " << alpha << '\n'
              << "n: " << n_param << '\n'
              << "A : " << A << '\n'
              << "B : " << B << '\n'
              << "C : " << C << '\n'
              << "D : " << D << '\n'
              << "N : " << N << '\n';
}

double CrystalBall::callFunction(double x){
    if (sigma <= 0.0 || alpha <= 0.0 || n_param <= 1.0) {
        throw std::domain_error(
            "Crystal Ball requires sigma > 0, alpha > 0, and n > 1.");
    }

    const double abs_alpha = std::abs(alpha);
    const double t = (x - mean) / sigma;

    const double A = std::pow(n_param / abs_alpha, n_param)
                   * std::exp(-0.5 * abs_alpha * abs_alpha);

    const double B = n_param / abs_alpha - abs_alpha;

    const double C = (n_param / abs_alpha)
                   * (1.0 / (n_param - 1.0))
                   * std::exp(-0.5 * abs_alpha * abs_alpha);

    const double D = sqrt(std::numbers::pi / 2.0)
                   * (1.0 + std::erf(abs_alpha / sqrt(2.0)));

    const double N = 1.0 / (sigma * (C + D));

    if (t > -abs_alpha) {
        return N * std::exp(-0.5 * t * t);
    }

    return N * A * std::pow(B - t, -n_param);
}

std::vector<double> SampleMET(FiniteFunction& function, double stddev, int Npoints){

    unsigned int seed = 42;
    const double r_min = function.rangeMin();
    const double r_max = function.rangeMax();

 
        std::mt19937 mtEngine{seed};
        
        std::uniform_real_distribution<double> uniform(r_min,r_max);
        double xi = uniform(mtEngine);

        std::vector<double> sampled_pts;

    for(int i=0;i<Npoints;i++){

        std::normal_distribution<double> normal{xi, stddev};
        const double y = normal(mtEngine);

        const double f_xi = function.callFunction(xi); 
        const double f_y = function.callFunction(y);

        const double acceptance = std::min( f_y/f_xi , 1.0 );

        std::uniform_real_distribution<double> uniformT(0.0,1.0);
        const double T = uniformT(mtEngine);

        if(T < acceptance){
            xi = y;
        }
        
        sampled_pts.push_back(xi);
    }


    return sampled_pts;
}
    