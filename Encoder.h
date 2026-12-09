#ifndef ENCODER_H
#define ENCODER_H

#include<iostream>
#include<cstdlib>
#include<string>
#include<fstream>
#include<map>
#include<cmath>
#include<cstdint>
#include"color.h"
#include"Coder.h"

using namespace std;

class Encoder
{
private:
    map<char,double> freq;
    map<char,int> occ;
    unsigned cumfreq;

    //metodo che restituisce la frequenza dei caratteri
    void readFreq(string in);

    //calcolo probabilità dei singoli caratteri
    void model();

    //calcola dell'entropia teorica
    void entropia();

    //scrittura intestazione e codifica su file
    void writeOutFile(string out, const string& bits);

public:
    Encoder(){cumfreq = 0;}

    //processo di codifica
    void encoding(string inFile,string outFile);

    ~Encoder(){}
};

#endif //ENCODER_H
