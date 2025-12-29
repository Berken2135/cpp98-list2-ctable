#include <iostream>
#include <string>
#include "CTable.h"
using namespace std;






int main() {
    CNumber a,b,c,d;
    a= 368;
    b=a;
    cout<<"a: "<<a<<endl;
    cout<<"b: "<<b<<endl;
    a=999;
    cout<<"after changing a:\n ";
    cout<<"a = "<<a<<"\n";
    cout<<"b = "<<b<<"\n";
    c=1;
    d=c+a;
    cout<<"c+a = "<<d<<"\n";
    a=0;b=0;
    cout<<"0+0 = "<<(a+b)<<"\n";
    a=0;b=456;
    cout<<"0+456 = "<<(a+b)<<"\n";
    CNumber c_num_0,c_num_1;
    c_num_0=225;
    c_num_1=1567;
    c_num_0=c_num_1;
    cout<<"OK: = "<<c_num_0<<"\n";
    CNumber testNum;
    testNum=1968;
    cout<<"sToStr() test =  = "<<testNum.sToString()<<endl;
    CNumber x,y;
    x=-1234;
    y=567;
    cout<<"x = "<<x<<endl;
    cout<<"y = "<<y<<endl;
    CNumber a_num,b_num,c_num,d_num;
    a_num=-50;
    b_num=60;
    c_num=1000;
    d_num=125;
    cout<<"a_num + b_num = = "<<(a_num + b_num)<<endl;
    cout<<"a_num - b_num = "<<(a_num - b_num)<<endl;
    cout<<"a_num * b_num = "<<(a_num * b_num)<<endl;
    cout<<"a_num / b_num = "<<(a_num / b_num)<<endl;
    cout<<"c_num / d_num = "<<(c_num / d_num)<<endl;

    return 0;
}