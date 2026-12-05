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
    normal_f.printInfo();

    CauchyLorentz cl_f;
    cl_f.printInfo();

    CrystalBall cb_f;
    cb_f.printInfo();


    return 0;
}