#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include "govee.h"

// #include <unistd.h>
//#include <stdarg.h>
//#include <sys/timeb.h>
//#include <stdint.h>
//#include <string.h>
//#include <sys/socket.h>
//#include <errno.h>
//#include "camera.h"
// #include "message.h"
//#include "mqtt.h"

#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0]))


int main(int argc, char *argv[])
{
   govee_program_e
      program;

   printf("Govee select \n");

   {
      int c;

      static struct option long_options[] = {
	 {"white-blue-dot",        0,                 0, 'w'},
	 {"help",                  0,                 0,   0},
	 {0,                       0,                 0,   0}
      };

      while (1) {
	 int option_index = 0;

	 c = getopt_long (argc, argv, "w", long_options, &option_index);
	 if (c == -1)
	    break;

	 switch (c) {

	     case 'w': /* white with blue dot moving along */
		program = GOVEE_PROGRAM_WHITE_BLUE_DOT;
		break;

	     default:
	     case 'h':
		printf("govee - select and download a given light show\n\n");
		printf("Usage:\n");
		printf("\tgovee program_number \n\n");
		printf("\t-w, white-blue-dot: all white with blue dot chasing around house\n");
		exit(0);
	 }
      }
   }

   /*
    * handle the selection
    */
   switch(program) {
       case GOVEE_PROGRAM_WHITE_BLUE_DOT:
	  white_blue_dot();
	  break;
   }

   printf("govee exit\n");

   exit(0);
}
