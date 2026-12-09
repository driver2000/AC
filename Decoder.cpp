#include "Decoder.h"

using namespace std;

//legge e verifica intestazione (cumfreq, occorrenze, lunghezza, CRC32) e flusso di bit
void Decoder::readInfo(string in)
{
    ifstream ifile(in.c_str(),ios::binary);
    if (ifile.fail())
    {
        cerr<<RED<<"Impossibile aprire il file di input"<<endl;
        exit(1);
    }
    string f((istreambuf_iterator<char>(ifile)),istreambuf_iterator<char>());
    size_t p = 0;
    bool ok = true;
    auto get32 = [&]() -> uint32_t {
        if (f.size() - p < 4) { ok = false; p = f.size(); return 0; }
        uint32_t v = 0;
        for (int k = 0; k < 4; ++k) v = (v<<8)|(unsigned char)f[p++];
        return v;
    };
    cumfreq = get32();
    long long z = cumfreq;
    while (ok && z > 0)
    {
        if (p >= f.size()) { ok = false; break; }
        char ch = f[p++];
        int val = get32();
        if (!ok || val <= 0 || !occ.insert(pair<char,int>(ch,val)).second) { ok = false; break; }
        z -= val;
    }
    uint32_t len = get32();
    size_t crcPos = p;
    uint32_t crc = get32();
    if (ok && z == 0 && f.size() - p == len
        && crc == crc32(f.data() + p,len,crc32(f.data(),crcPos)))
        bits.assign(f,p,len);
    else
    {
        cerr<<RED<<"File .ac non valido o danneggiato"<<endl;
        exit(1);
    }
}

//processo di decodifica
void Decoder::decoding(string in,string out)
{
    readInfo(in);
    cout<<YELLOW<<" >> Calcolo delle occorrenze..."<<endl;
    cout<<YELLOW<<" >> Processo di decodifica avviato..."<<endl<<"    ";
    ofstream ofile(out.c_str(),ios::trunc | ios::binary);
    if (ofile.fail())
    {
        cerr<<RED<<"Impossibile aprire il file"<<endl;
        exit(1);
    }

    struct Sym { char ch; uint64_t lo, hi; };
    vector<Sym> syms;
    uint64_t run = 0;
    for (map<char,int>::iterator it = occ.begin(); it != occ.end(); ++it)
    {
        Sym s = { it->first, run, run + it->second };
        syms.push_back(s);
        run += it->second;
    }

    size_t pos = 0; // indice del bit; oltre la fine del file leggo 0
    auto next = [&]() -> uint64_t {
        size_t byte = pos >> 3;
        int b = byte < bits.size() ? ((bits[byte] >> (7 - (pos & 7))) & 1) : 0;
        ++pos;
        return b;
    };

    uint64_t low = 0, high = AC_TOP, value = 0;
    if (cumfreq)
        for (int i = 0; i < AC_BITS; ++i) value = (value << 1) | next();
    for (unsigned i = 0; i < cumfreq; ++i)
    {
        cout<<GREEN<<".";
        uint64_t r = (high - low + 1) / cumfreq;
        uint64_t v = (value - low) / r;
        size_t k = 0;
        while (k + 1 < syms.size() && v >= syms[k].hi) ++k;
        ofile.put(syms[k].ch);
        high = low + r * syms[k].hi - 1;
        low  = low + r * syms[k].lo;
        for (;;)
        {
            if (high < AC_HALF) {}
            else if (low >= AC_HALF) { low -= AC_HALF; high -= AC_HALF; value -= AC_HALF; }
            else if (low >= AC_QUARTER && high < AC_HALF + AC_QUARTER)
            { low -= AC_QUARTER; high -= AC_QUARTER; value -= AC_QUARTER; }
            else break;
            low <<= 1;
            high = (high << 1) | 1;
            value = (value << 1) | next();
        }
    }
    cout<<GREEN<<endl<<"\a >> File decodificato"<<endl;
}
