#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <bluetooth/bluetooth.h>
#include <bluetooth/rfcomm.h>
#include "govee.h"

static const char *dest_mac = "70:2a:d5:fb:bf:01";

int bt_send(int sock, const void *buf, size_t len) {
    const uint8_t *ptr = (const uint8_t *)buf;
    size_t total_sent = 0;

    while (total_sent < len) {
	ssize_t sent = write(sock, ptr + total_sent, len - total_sent);
	if (sent <= 0) {
	    perror("Failed to send data");
	    return -1;
	}
	total_sent += sent;
    }
    return 0;
}

/*-------------------------------------------------------------------------
 *
 * name:        bt_connect
 *
 * description: open a connection to the Govee device over bluetooth
 *
 * input:       none
 *
 * output:      sock - socket that is now writable by the caller
 *
 *-------------------------------------------------------------------------*/
int bt_connect(void)
{
   struct sockaddr_rc addr = { 0 };

   // 1. Allocate an RFCOMM socket
   int sock = socket(AF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM);
   if (sock < 0) {
	perror("Socket creation failed");
	return 1;
    }

   // 2. Set destination parameters (RFCOMM Channel 1)
   addr.rc_family = AF_BLUETOOTH;
   addr.rc_channel = (uint8_t) 2;
   str2ba(dest_mac, &addr.rc_bdaddr);

   // 3. Connect to the external Bluetooth device
   printf("Connecting to %s...\n", dest_mac);
   if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
      perror("Connection failed");
      close(sock);
      return 1;
   }
   printf("Connected.\n");

#if 0
   // 4. Prepare a block of data (e.g., 4KB binary buffer)
   size_t block_size = 4096;
   uint8_t *data_block = malloc(block_size);
   if (!data_block) {
      perror("Memory allocation failed");
      close(sock);
      return 1;
   }
   memset(data_block, 0xAB, block_size); // Fill with sample bytes

   // 5. Transmit the entire block
   if (send_all(sock, data_block, block_size) == 0) {
      printf("Successfully transmitted %zu bytes.\n", block_size);
   }

   // 6. Clean up
   free(data_block);
   close(sock);
#endif
   return sock;
}
