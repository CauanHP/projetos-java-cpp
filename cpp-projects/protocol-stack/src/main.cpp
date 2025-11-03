#include "protocol_stack.h"
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Network Protocol Stack Demo ===\n\n";
    
    ProtocolStack stack;
    
    // Create and send packet
    std::vector<uint8_t> payload = {'H', 'e', 'l', 'l', 'o'};
    Packet packet(payload);
    stack.send(packet);
    
    // Simulate receiving packet with headers
    std::vector<uint8_t> rawData = {
        0x45, 0x00,         // Network header
        0x12, 0x34,         // Transport header
        0xDE, 0xAD, 0xBE, 0xEF, // App header
        'W', 'o', 'r', 'l', 'd'  // Payload
    };
    stack.receive(rawData);
    
    return 0;
}



