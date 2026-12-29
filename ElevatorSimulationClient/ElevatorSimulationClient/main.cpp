#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "udp_client.h"
#include "components.h"
#include "commands.h"
#include <thread>

void main_loop();

int main() {
    start_connection();
    std::thread thread(update_states);
    thread.detach();

    main_loop();

    closeUdp();
    return 0;
}

/*
only use these commands:
MOTOR_UP
MOTOR_DOWN
MOTOR_START
MOTOR_STOP
*/

/*
* these variables (or you could also call them states)
* are updated only by the simulation, you don't change them by yourself
*/

int endswitch_1;
int endswitch_2;
int endswitch_3;
int endswitch_4;

int button_1_floor;
int button_2_floor;
int button_3_floor;
int button_4_floor;

int button_1_elevator;
int button_2_elevator;
int button_3_elevator;
int button_4_elevator;

/*
* you can have here your own variables here
*/

void main_loop() {
    while (1) {
        Sleep(10);
        //Here is were you put your own code
        if (button_4_floor) {
            send_message(MOTOR_UP);
            send_message(MOTOR_START);
        }
    }
}