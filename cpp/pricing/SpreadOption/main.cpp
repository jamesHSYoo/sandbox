#include <iostream>
#include <chrono> // 타이머 기능을 위해 필요

#include "index.h"
#include "mathlib.h"
#include "yield.h"
#include "product.h"
#include "price.h"

using namespace std;

int main(){

    double S1, S2, X, r, q1,q2, sigma1, sigma2, rho, T;
    int n_step, n_spot;
    unsigned long n_sim;

    S1 = 110.0;
    S2 = 100.0;
    X = 110.0;
    r = 0.05;
    q1 = 0.01;
    q2 = 0.015;
    sigma1 = 0.2;
    sigma2 = 0.3;
    rho = 0.5;
    T = 1.0;

    n_step = 100;
    n_sim = 30000;
    n_spot = 200;

    CIndex index1(S1, sigma1, q1);
    CIndex index2(S2, sigma2, q2);

    CYield yield(r);
    CProduct soption("Call", X, T);
    soption.m_correlation = rho;
    CPrice price;

    price.spread_option_price(index1, index2, yield, soption);
    cout << "해석해에 의한 옵션가치 : " << price.m_price << endl;

    price.binomial_tree_spread_option_price(index1, index2, yield, soption, n_step);
    cout << "Binomial Tree에 의한 옵션가치 : " << price.m_price << endl;

    //price.binomial_tree_spread_option_price(index1, index2, yield, soption, n_step);
    //cout<<"Binomial Tree에 의한 옵션가격: "<<price.m_price<<endl;
    //price.trinomial_tree_spread_option_price(index1, index2, yield, soption, n_step);
    //cout<<"Trinomial Tree에 의한 옵션가격: "<<price.m_price<<endl;
    //price.imlicit_fdm_spread_option_price(index1, index2, yield, soption, n_step, n_spot);
    //cout<<"Implicit FDM에 의한 옵션가격: "<<price.m_price << endl;
}