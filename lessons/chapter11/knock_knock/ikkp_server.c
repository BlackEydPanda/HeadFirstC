#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <arpa/inet.h>
#include <strings.h>
#include <sys/socket.h>
#include <unistd.h>

void error(char *msg) {
  fprintf(stderr, "%s: %s\n", msg, strerror(errno));
  exit(1);
}

int open_listener_socket() {
  int s = socket(PF_INET, SOCK_STREAM, 0);
  if (s == -1)
    error("Can't open socket");

  return s;
}

int say(int socket, char *s) {
  int result = send(socket, s, strlen(s), 0);
  if (result == -1)
    fprintf(stderr, "Error talking to the client: %s\n", strerror(errno));
  return result;
}

void bind_to_port(int socket, int port) {
  struct sockaddr_in name;
  name.sin_family = PF_INET;
  name.sin_port = (in_port_t)htons(port);
  name.sin_addr.s_addr = htonl(INADDR_ANY);
  int reuse = 1;

  if (setsockopt(socket, SOL_SOCKET, SO_REUSEADDR, (char *)&reuse,
                 sizeof(int)) == -1)
    error("Can't set the reuse option on the socket");

  int c = bind(socket, (struct sockaddr *)&name, sizeof(name));
  if (c == -1)
    error("Can't bind to socket");
}

int read_in(int socket, char *buf, int len) {
  if (len < 2) {
    buf[0] = '\0';
    return 0;
  }

  int input_left = len;
  int received_chars = 0;

  do {
    received_chars = recv(socket, buf + (len - input_left), input_left, 0);

    if (received_chars < 0) {
      return received_chars;
    }
    input_left -= received_chars;
  } while (received_chars != 0 && buf[len - input_left - 1] != '\n');

  // TODO: Test
  buf[len - input_left > 2 ? len - input_left - 2 : 0] = '\0';
  return len - input_left;
}

int listener_socket;

int catch_signal(int sig, void (*handler)(int)) {
  struct sigaction action;
  action.sa_handler = handler;
  sigemptyset(&action.sa_mask);
  action.sa_flags = 0;
  return sigaction(sig, &action, NULL);
}

void handle_shutdown(int sig) {
  if (listener_socket)
    close(listener_socket);

  fprintf(stderr, "Bye!\n");
  exit(0);
}

int main() {
  if (catch_signal(SIGINT, handle_shutdown) == -1) {
    error("Can't map the handler");
  }
  listener_socket = open_listener_socket();

  bind_to_port(listener_socket, 30000);

  if (listen(listener_socket, 10) == -1)
    error("Can't listen");

  struct sockaddr_storage client_addr;
  unsigned int address_size = sizeof(client_addr);

  while (1) {
    puts("Waiting for connection");
    int connect_d =
        accept(listener_socket, (struct sockaddr *)&client_addr, &address_size);
    if (connect_d == -1) {
      close(connect_d);
      error("Can't open secondary socket");
    }

    if (!fork()) {
      close(listener_socket);
      if (say(connect_d, "Internet Knock-Knock Protocol Server\r\nVersion "
                         "1.0\r\nKnock! Knock!\r\n") != -1) {
        char response[50];
        if (read_in(connect_d, response, 14) > 0) {
          if (strcasecmp("Who's there?", response) == 0) {
            if (say(connect_d, "Oscar\r\n") != -1) {
              if (read_in(connect_d, response, 12) >= 0) {
                if (strcasecmp("Oscar who?", response) == 0) {
                  say(connect_d,
                      "Oscar silly question, you get a silly answer\r\n");
                } else
                  say(connect_d, "You should say: Oscar who?\n");
              }
            }
          } else {
            say(connect_d, "You should say: Who's there?\n");
          }
        }
      } else {
        close(connect_d);
        error("Can't send");
      }
      close(connect_d);
      return 0;
    }
    close(connect_d);
  }

  return 0;
}
