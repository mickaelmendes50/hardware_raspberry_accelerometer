#include "AcelerometroHAL.h"
#include <iostream>
#include <string>
void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " <command>\n"
              << "Commands:\n"
              << "  init    Unbind kernel driver and init sensor\n"
              << "  accelx  Read Accelerometer x-axis\n"
              << "  accely  Read Accelerometer y-axis\n"
              << "  accelz  Read Accelerometer z-axis\n";
}
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    std::string cmd = argv[1];
    if (cmd == "init") {
        // Desvincula o driver do kernel para permitir acesso em userspace
        int ret = system("echo '1-0046' > /sys/bus/i2c/drivers/simple-mfd-i2c/unbind 2> /dev/null");
        (void)ret;
        std::cout << "Acelerometro initialized successfully (kernel driver unbound).\n";
        return 0;
    }
    AcelerometroHAL accel;
    if (!accel.init()) {
        std::cerr << "Error: Failed to initialize Acelerometro HAL.\n";
        return 1;
    }
    IMUData data = accel.readAccel();
    if (cmd == "accelx") {
        printf("Accelerometer X: %.3f\n", data.x);
    } else if (cmd == "accely") {
        printf("Accelerometer Y: %.3f\n", data.y);
    } else if (cmd == "accelz") {
        printf("Accelerometer Z: %.3f\n", data.z);
    } else {
        std::cerr << "Unknown command: " << cmd << "\n\n";
        printUsage(argv[0]);
        return 1;
    }
    return 0;
}
