#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <vector>
#include <string>

using BYTE = uint8_t;
using WORD = uint16_t;
using INSRTUCTION = uint8_t;

class out_of_cycles : std::out_of_range {
public:
  out_of_cycles(const std::string& what_arg) : std::out_of_range(what_arg) {}
  ~out_of_cycles() {}
};

const INSRTUCTION LDA_IM = 0xA9;

struct Memory {
  std::vector<BYTE> bytes;
};

struct CPU {
  /* 
   *  Registers 
   * */ 

  uint16_t address_bus;
  uint8_t data_bus;

  BYTE A,X,Y,S;
  WORD PC;

  /*
   *  Flags NV1B DIZC (Stored as register P, abstracted for this project)
   * */
  struct Flags {
    uint8_t C : 1;
    uint8_t Z : 1;
    uint8_t I : 1;
    uint8_t D : 1;

    uint8_t B : 1;
    uint8_t V : 1;
    uint8_t N : 1;
  } P;

  void reset() {
    this->PC = 0xFFFC;
    this->S -= 3;
    this->P.I = 0x01;
  }

  void startup() {
    this->PC = 0xFFFC;
    this->S = 0x00 - 3;
    this->P.I = 0x01;
  }

  INSRTUCTION fetch(uint32_t& cycles, Memory& mem) {
    if (cycles <= 0)
      throw out_of_cycles("Out of cycles");
    this->address_bus = this->PC;
    cycles -= 1;

    return mem.bytes[this->address_bus];
  }

  void decode();

  void execute();

};



/* 
 *  Control Unit
 * */
int main (int argc, char *argv[]) {
  
  /*  
   *  2KB of emulated main memory
   * */

  std::vector<BYTE> bytes(0xFFFF);
  Memory mem = Memory {
    .bytes = bytes
  };

  CPU cpu = CPU {
    .A = 0x00,
    .X = 0x00,
    .Y = 0x00,
    .S = 0x00,
    .PC = 0x0000,
    .P = CPU::Flags {
      .C = 0x00,
      .Z = 0x00,   
      .I = 0x00,
      .D = 0x00,
      .V = 0x00,
      .N = 0x00
    }
  };

  /*
   * Quick example using LDA #10 (loads 0x0A into the accumulator)
   */

  cpu.startup();

  uint32_t cycles = 2;

  mem.bytes[0xFFFC] = LDA_IM;
  INSRTUCTION instr = cpu.fetch(cycles, mem);
  cpu.PC++;

  std::cout << "Instruction: " << std::hex << instr << "\n";

  return 0;
}
