#include <systemc.h>
#include "memoria.h"

int sc_main(int, char**) {
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> enable, write;
    sc_signal<sc_uint<8>> address, data_in;
    sc_signal<sc_uint<8>> data_out;

    Memoria mem("Memoria");
    mem.clk(clk);
    mem.enable(enable);
    mem.write(write);
    mem.address(address);
    mem.data_in(data_in);
    mem.data_out(data_out);

    // Inicialización
    enable = false; write = false; address = 0; data_in = 0;
    sc_start(5, SC_NS);   // tiempo para estabilizar
    enable = true;

    auto write_cycle = [&](uint8_t addr, uint8_t val) {
        write = true;
        address = addr;
        data_in = val;
        sc_start(10, SC_NS); // 1 flanco positivo
        std::cout << sc_time_stamp() << " WRITE  [0x"
                  << std::hex << (int)addr << "] = 0x" << (int)val << std::dec << std::endl;
    };

    auto read_cycle = [&](uint8_t addr) {
        write = false;
        address = addr;
        sc_start(10, SC_NS); // 1 flanco positivo
        std::cout << sc_time_stamp() << " READ   [0x"
                  << std::hex << (int)addr << "] -> 0x"
                  << (int)data_out.read().to_uint() << std::dec << std::endl;
    };

    // Escribe 3 valores
    write_cycle(0x10, 0xAA);
    write_cycle(0x22, 0x55);
    write_cycle(0x7F, 0xC3);

    // Lee las 3 direcciones
    read_cycle(0x10);
    read_cycle(0x22);
    read_cycle(0x7F);

    sc_stop();
    return 0;
}
