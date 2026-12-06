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
    f.plotData(data,100,true);
    f.plotFunction();

    Normal normal_f;
    std::vector<double> normal_pts;
    normal_f.setMean(-2.0);
    normal_f.setSigma(2.0);
    normal_f.setRangeMin(-10.);
    normal_f.setRangeMax(10.);
    normal_f.printInfo();
    normal_f.plotData(data,100,true);
    normal_f.plotFunction();
    normal_pts = SampleMET(normal_f,3.0,100000);
    normal_f.plotData(normal_pts,100,false);

    CauchyLorentz cl_f;
    std::vector<double> clf_pts;

    cl_f.setGamma(1.8);
    cl_f.setX0(-2.0);
    cl_f.setRangeMin(-10.);
    cl_f.setRangeMax(10.);
    cl_f.printInfo();
    cl_f.plotData(data,100,true);
    cl_f.plotFunction();
    clf_pts = SampleMET(cl_f,3.0,100000);
    cl_f.plotData(clf_pts,100,false);

    CrystalBall cb_f;
    std::vector<double> cbf_pts;
    cb_f.setMean(-2.0);
    cb_f.setSigma(2.0);
    cb_f.setAlpha(5);
    cb_f.setNparam(3.0);
    cb_f.setRangeMin(-10.);
    cb_f.setRangeMax(10.);
    cb_f.printInfo();
    cb_f.plotData(data,100,true);
    cb_f.plotFunction();
    cbf_pts = SampleMET(cb_f,3.0,100000);
    cb_f.plotData(cbf_pts,100,false);

    return 0;
}