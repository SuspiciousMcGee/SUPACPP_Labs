#pragma once

#include "FiniteFunctions.h"

class Normal : public FiniteFunction{
    public:
        Normal();
        void printInfo();
        double callFunction(double x);

    private:
        double sigma;
        double mean;

};

class CauchyLorentz : public FiniteFunction{
    public:    
        CauchyLorentz();
        void printInfo();
        double callFunction(double x);

    private:
        double gamma;
        double x0;
};

class CrystalBall : public FiniteFunction{
    public:
        CrystalBall();
        void printInfo();
        double callFunction(double x);

    private:
        double alpha;
        double n_param;
};


