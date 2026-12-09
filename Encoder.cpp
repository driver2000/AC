#include "Encoder.h"

//metodo che restituisce la frequenza dei caratteri
void Encoder::readFreq(string in)
{
    ifstream ifile(in.c_str(),ios::binary);
    if (ifile.fail())
    {
        cerr<<RED<<"Impossibile aprire il file di input"<<endl;
        exit(1);
    }
    char ch;
    while (ifile.get(ch))
    {
        ++cumfreq;
        ++occ[ch];
        freq[ch] = 0.0;
    }
}

//calcolo probabilità
void Encoder::model()
{
    for (map<char,double>::iterator it = freq.begin(); it != freq.end(); ++it)
        it->second = occ[it->first] / static_cast<double>(cumfreq);
}

//scrittura intestazione (cumfreq, occorrenze, lunghezza e CRC32) e codifica su file
void Encoder::writeOutFile(string out, const string& bits)
{
    ofstream ofile(out.c_str(),ios::trunc | ios::binary);
    if (ofile.fail())
    {
        cerr<<RED<<"Impossibile aprire il file"<<endl;
        exit(1);
    }
    string hdr;
    auto put32 = [&hdr](uint32_t v){ for (int s = 24; s >= 0; s -= 8) hdr.push_back((v >> s) & 255); };
    put32(cumfreq);
    for (map<char,int>::iterator itOcc = occ.begin(); itOcc != occ.end(); ++itOcc)
    {
        hdr.push_back(itOcc->first);
        put32(itOcc->second);
    }
    put32(bits.size());
    uint32_t crc = crc32(bits.data(),bits.size(),crc32(hdr.data(),hdr.size()));
    put32(crc);
    ofile.write(hdr.data(),hdr.size());
    ofile.write(bits.data(),bits.size());
}

//processo di codifica
void Encoder::encoding(string in,string out)
{
    readFreq(in);
    cout<<YELLOW<<" >> Calcolo delle occorrenze..."<<endl;
    if (cumfreq) model();
    cout<<YELLOW<<" >> Calcolo delle probabilità..."<<endl;
    cout<<YELLOW<<" >> Processo di codifica avviato..."<<endl<<"    ";

    // frequenze cumulative [lo,hi) per ogni simbolo
    map<char,pair<uint64_t,uint64_t> > cum;
    uint64_t run = 0;
    for (map<char,int>::iterator it = occ.begin(); it != occ.end(); ++it)
    {
        cum[it->first] = make_pair(run,run + it->second);
        run += it->second;
    }

    string bits;
    if (cumfreq)
    {
        unsigned char cur = 0;
        int nbits = 0;
        uint64_t pending = 0;
        auto put = [&](int b){ cur = (cur << 1) | b; if (++nbits == 8) { bits.push_back(cur); cur = 0; nbits = 0; } };
        auto emit = [&](int b){ put(b); for (; pending; --pending) put(!b); };

        ifstream ifile(in.c_str(),ios::binary);
        uint64_t low = 0, high = AC_TOP;
        char ch;
        while (ifile.get(ch))
        {
            cout<<GREEN<<".";
            pair<uint64_t,uint64_t> c = cum[ch];
            uint64_t r = (high - low + 1) / cumfreq;
            high = low + r * c.second - 1;
            low  = low + r * c.first;
            for (;;)
            {
                if (high < AC_HALF) emit(0);
                else if (low >= AC_HALF) { emit(1); low -= AC_HALF; high -= AC_HALF; }
                else if (low >= AC_QUARTER && high < AC_HALF + AC_QUARTER)
                { ++pending; low -= AC_QUARTER; high -= AC_QUARTER; }
                else break;
                low <<= 1;
                high = (high << 1) | 1;
            }
        }
        ++pending;
        emit(low < AC_QUARTER ? 0 : 1);
        while (nbits) put(0);
    }
    writeOutFile(out,bits);

    unsigned sizeOutput = 12 + 5*occ.size() + bits.size();
    float ratio = cumfreq ? 100.0f - sizeOutput*100.0f/cumfreq : 0.0f;
    cout<<YELLOW<<"\n >> Size Input  : "<<cumfreq<<" byte"<<endl;
    cout<<YELLOW<<" >> Size Output : "<<sizeOutput<<" byte"<<endl;
    entropia();
    cout<<YELLOW<<" >> Rapporto di compressione : "<<ratio<<" %"<<endl;
    cout<<GREEN<<"\a >> File codificato"<<endl;
}

void Encoder::entropia()
{
    double H = 0.0;
    for (map<char,double>::iterator it = freq.begin(); it != freq.end(); ++it)
        H += it->second * log2(it->second);
    cout<<YELLOW<<" >> Entropia teorica : "<<-H<<" bits"<<endl;
}
