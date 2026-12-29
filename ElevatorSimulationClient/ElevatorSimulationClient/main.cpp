#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "udp_client.h"
#include "components.h"
#include "commands.h"
#include <thread>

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

void main_loop();

int main() {
    start_connection();
    std::thread thread(update_states);
    thread.detach();

    main_loop();

    closeUdp();
    return 0;
}

int first_floor_success = 0;
int second_floor_success = 0;
int third_floor_success = 0;
int fourth_floor_success = 0;

int first_floor_request = 0;
int second_floor_request = 0;
int third_floor_request = 0;
int fourth_floor_request = 0;



int elevator_standpoint = 0;

void main_loop() {
    while (1) {
        Sleep(10);
        if (button_1_floor == 1) {
            if (elevator_standpoint != 1) {
                send_message(MOTOR_DOWN);
                send_message(MOTOR_START);
                first_floor_request = 1;
            }
        }
        if (button_2_floor == 1) {
            if (elevator_standpoint != 2) {
                second_floor_request = 1;
                if(elevator_standpoint > 2)
                    send_message(MOTOR_DOWN);
                else
                    send_message(MOTOR_UP);
                send_message(MOTOR_START);
            }
        }
        if (button_3_floor == 1) {
            if (elevator_standpoint != 3) {
                third_floor_request = 1;
                if(elevator_standpoint > 3)
                    send_message(MOTOR_DOWN);
                else
                    send_message(MOTOR_UP);
                send_message(MOTOR_START);
            }
        }
        if (button_4_floor == 1) {
            if (elevator_standpoint != 4) {
                fourth_floor_request = 1;
                send_message(MOTOR_UP);
                send_message(MOTOR_START);
            }
        }
        if ((endswitch_1 == 1) && (first_floor_success != 1) && (first_floor_request == 1)) {
            send_message(MOTOR_STOP);
            first_floor_success = 1;
            first_floor_request = 0;
            elevator_standpoint = 1;
        }
        if ((endswitch_2 == 1) && (second_floor_success != 1) && (second_floor_request == 1)) {
            send_message(MOTOR_STOP);
            second_floor_success = 1;
            second_floor_request = 0;
            elevator_standpoint = 2;
        }
        if ((endswitch_3 == 1) && (third_floor_success != 1) && (third_floor_request == 1)) {
            send_message(MOTOR_STOP);
            third_floor_success = 1;
            third_floor_request = 0;
            elevator_standpoint = 3;
        }
        if ((endswitch_4 == 1) && (fourth_floor_success != 1) && (fourth_floor_request == 1)) {
            send_message(MOTOR_STOP);
            fourth_floor_success = 1;
            fourth_floor_request = 0;
            elevator_standpoint = 4;
        }
        if ((endswitch_1 == 0) && (first_floor_success == 1)) {
            first_floor_success = 0;
        }
        if ((endswitch_2 == 0) && (second_floor_success == 1)) {
            second_floor_success = 0;
        }
        if ((endswitch_3 == 0) && (third_floor_success == 1)) {
            third_floor_success = 0;
        }
        if ((endswitch_4 == 0) && (fourth_floor_success == 1)) {
            fourth_floor_success = 0;
        }
    }
}