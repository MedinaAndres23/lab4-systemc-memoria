#ifndef MEMORIA_H
#define MEMORIA_H

#include <systemc.h>

SC_MODULE(Memoria) {
    sc_in<bool> clk;
    sc_in<bool> enable;
    sc_in<bool> write;                 // 1=escribe, 0=lee
    sc_in<sc_uint<8>> address;         // 0..255
    sc_in<sc_uint<8>> data_in;         // dato a escribir
    sc_out<sc_uint<8>> data_out;       // dato leído

    sc_uint<8> mem[256];

    void proc() {
        if (enable.read()) {
            unsigned addr = address.read().to_uint();
            if (write.read()) {
                mem[addr] = data_in.read();     // write-through
            }
            data_out.write(mem[addr]);          // lectura sincrónica reflejada
        } else {
            data_out.write(0);                  // deshabilitado
        }
    }

    SC_CTOR(Memoria) {
        for (int i = 0; i < 256; ++i) mem[i] = 0;
        SC_METHOD(proc);
        sensitive << clk.pos();  // flanco positivo
        dont_initialize();
    }
};

#endif
