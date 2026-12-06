#include <iostream>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"
#include <string>
#include <fstream>
#include <vector>
#include <cmath>

std::vector<double> readData(const std::string& filename="Outputs/data/MysteryData20220.txt"){


    std::ifstream data_file(filename);
    
    
    if (!data_file) {
        throw std::runtime_error("Could not open data file: " + filename);
    }

    std::vector<double> data;

    double x;
    while(data_file >> x){

        data.push_back(x);
    }

    return data;
}

void testFunction(){

    std::cout << "Testing Finite Functions class" <<std::endl;
    bool run_again = true;

    while (run_again) {
        
        int choice;
        std::string filename;
        double sigma;
        int Npoints;

        std::cout << "Choose a function:\n"
                << "0. Default (Metropolis not implemented)\n"
                << "1. Normal\n"
                << "2. Cauchy-Lorentz\n"
                << "3. Crystal Ball\n"
                << "Enter choice: ";
        if (!(std::cin >> choice) || choice < 0 || choice > 3) {
            throw std::runtime_error("Invalid function choice.");
        }
        if(choice != 0){
            std::cout << "Enter Metropolis standard deviation: ";
            if (!(std::cin >> sigma) || sigma <= 0.0) {
                throw std::runtime_error("Standard deviation must be positive.");
            }

            std::cout << "Enter number of samples: ";
            if (!(std::cin >> Npoints) || Npoints <= 0) {
                throw std::runtime_error("Number of samples must be positive.");
            }
        }  
        std::vector<double> data = readData();

        switch(choice){

            case 0: {
                    FiniteFunction f;
                    f.setRangeMin(-10.);
                    f.setRangeMax(10.);
                    f.setOutfile("DefaultFunctionSimpson");
                    f.plotData(data,100,true);
                    f.plotFunction();
                    break;
            }

            case 1: {
                    Normal normal_f;
                    std::vector<double> normal_pts;
                    normal_f.setMean(-2.0);
                    normal_f.setSigma(2.0);
                    normal_f.setRangeMin(-10.);
                    normal_f.setRangeMax(10.);
                    normal_f.printInfo();
                    normal_f.plotData(data,100,true);
                    normal_f.plotFunction();
                    normal_pts = SampleMET(normal_f,sigma,Npoints);
                    normal_f.plotData(normal_pts,100,false);
                    break;

            }

            case 2: {
                    CauchyLorentz cl_f;
                    std::vector<double> clf_pts;

                    cl_f.setGamma(1.8);
                    cl_f.setX0(-2.0);
                    cl_f.setRangeMin(-10.);
                    cl_f.setRangeMax(10.);
                    cl_f.printInfo();
                    cl_f.plotData(data,100,true);
                    cl_f.plotFunction();
                    clf_pts = SampleMET(cl_f,sigma,Npoints);
                    cl_f.plotData(clf_pts,100,false);
                    break;
            }

            case 3: {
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
                    cbf_pts = SampleMET(cb_f,sigma,Npoints);
                    cb_f.plotData(cbf_pts,100,false);
                    break;
            }
        }

        char answer;
        std::cout << "\nRun another function? (y/n): ";
        if (!(std::cin >> answer) || (answer != 'y' && answer != 'Y')) {
            run_again = false;

        }
    }

}

int main(){

    testFunction();

    return 0;
}