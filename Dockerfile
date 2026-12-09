FROM gcc:14
WORKDIR /src
COPY *.h *.cpp ./
RUN g++ -std=c++17 -O2 -Wall -o /usr/local/bin/ac main.cpp Encoder.cpp Decoder.cpp
WORKDIR /data
ENTRYPOINT ["ac"]
