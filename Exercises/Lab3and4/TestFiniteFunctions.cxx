#include <iostream>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"
#include <string>
#include <fstream>
#include <vector>
#include <cmath>

int main(){
    std::cout << "Testing Finite Functions class" <<std::endl;


    std::ifstream data_file("Outputs/data/MysteryData20220.txt");
    
    if (!data_file) {
        std::cerr << "Could not open MysteryData file \n";
        return 1;
    }

    std::string firstline;
    std::vector<double> data;
    int line_num = 0;

    double x;
    while(data_file >> x){

        data.push_back(x);
        line_num++;
    }


    FiniteFunction f;
    f.setRangeMin(-10.);
    f.setRangeMax(10.);
    f.setOutfile("DefaultFunctionSimpson");
    f.plotData(data,150,true);
    f.plotFunction();

    Normal normal_f;
    normal_f.setMean(-2.0);
    normal_f.setSigma(2.0);
    normal_f.setRangeMin(-10.);
    normal_f.setRangeMax(10.);
    normal_f.printInfo();
    normal_f.plotData(data,150,true);
    normal_f.plotFunction();

    CauchyLorentz cl_f;
    cl_f.setGamma(2.0);
    cl_f.setX0(-2.0);
    cl_f.setRangeMin(-10.);
    cl_f.setRangeMax(10.);
    cl_f.printInfo();
    cl_f.plotData(data,150,true);
    cl_f.plotFunction();

    CrystalBall cb_f;
    cb_f.setMean(-2.0);
    cb_f.setSigma(2.0);
    cb_f.setAlpha(1.5);
    cb_f.setNparam(3.0);
    cb_f.setRangeMin(-10.);
    cb_f.setRangeMax(10.);
    cb_f.printInfo();
    cb_f.plotData(data,150,true);
    cb_f.plotFunction();

    return 0;
}