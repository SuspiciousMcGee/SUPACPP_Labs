#pragma once

#include "FiniteFunctions.h"

class Normal : public FiniteFunction{
    public:
        Normal();
        void printInfo();
        double callFunction(double x);
        void setMean(double m);
        void setSigma(double s);

    private:
        double sigma;
        double mean;

};

class CauchyLorentz : public FiniteFunction{
    public:    
        CauchyLorentz();
        void printInfo();
        double callFunction(double x);
        void setGamma(double g);
        void setX0(double xval);

    private:
        double gamma;
        double x0;
};

class CrystalBall : public FiniteFunction{
    public:
        CrystalBall();
        void printInfo();
        double callFunction(double x);
        void setMean(double m);
        void setSigma(double s);
        void setAlpha(double a);
        void setNparam(double n);

    private:
        double mean;
        double sigma;
        double alpha;
        double n_param;
};

std::vector<double> SampleMET(FiniteFunction& function, double stddev, int Npoints);

