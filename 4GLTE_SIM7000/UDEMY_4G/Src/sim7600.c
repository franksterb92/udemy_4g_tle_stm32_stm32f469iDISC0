/*
 * sim7600.c
 *
 *  Created on: Mar 2, 2026
 *      Author: lastk
 */
#include "sim7600.h"

portType debug_port = DEBUG_PORT;
portType sim6700_port = SIM7600_PORT;

void sim7600_test(void){

	char temp_buf[10];
	char data[25];

	buffer_clear(sim6700_port);

	buffer_send_string("AT\r\n",sim6700_port);

	while(!is_response("AT\r\r\n")){}
	//while(!is_response("AT\r\r\n")){}

	get_str(5,temp_buf);

	sprintf(data,"response :%s\r\n",temp_buf);

	buffer_send_string(data,debug_port);
}
