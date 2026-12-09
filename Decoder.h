#ifndef DECODER_H
#define DECODER_H

#include<iostream>
#include<cstdlib>
#include<string>
#include<fstream>
#include<map>
#include<vector>
#include<cstdint>
#include"color.h"
#include"Coder.h"

using namespace std;

class Decoder
{
private:
    map<char,int> occ;
    unsigned cumfreq;
    string bits;

    //metodo che restituisce le informazioni necessarie per la decodifica
    void readInfo(string in);

public:
    Decoder(){cumfreq = 0;}

    //processo di decodifica
    void decoding(string inFile,string outFile);

    ~Decoder(){}
};

#endif //DECODER_H
