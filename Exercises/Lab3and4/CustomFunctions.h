#pragma once

#include "FiniteFunctions.h"

class Normal : public FiniteFunction{
    public:
       Normal(double mean = 0.0, double sigma = 1.0) : FiniteFunction(), sigma(sigma), mean(mean) {};

        void printInfo();
        double callFunction(double x);

    private:
        double sigma;
        double mean;

};

class CauchyLorentz : public FiniteFunction{
    public:    
        CauchyLorentz(double x0 = 0.0, double gamma = 1.0) : FiniteFunction(), gamma(gamma), x0(x0) {};
        void printInfo();
        double callFunction(double x);

    private:
        double gamma;
        double x0;
};

class CrystalBall : public FiniteFunction{
    public:
        CrystalBall(double alpha = 1.0, double n_param = 2.0) : FiniteFunction(), alpha(alpha), n_param(n_param) {};
        void printInfo();
        double callFunction(double x);

    private:
        double alpha;
        double n_param;
};


