#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void handle_msg(void);
void set_username(char *msg_buf);
void set_msg(char *msg_buf);

int main(void) 
{
    puts("--------------------------------------------\n"
         "|   ~Welcome to l33t-m$n ~    v1337        |\n"
         "--------------------------------------------");
    handle_msg();
    return 0;
}

void handle_msg(void) 
{
    char msg_buf[184]; 

    memset(&msg_buf[140], 0, 40);
    
    *(int *)&msg_buf[180] = 140; 

    set_username(msg_buf);
    set_msg(msg_buf);
    
    puts(">: Msg sent!");
}

void set_username(char *msg_buf) 
{
    char input_buffer[140];
    memset(input_buffer, 0, sizeof(input_buffer));

    puts(">: Enter your username");
    printf(">>: ");
    fgets(input_buffer, 128, stdin);

    for (int i = 0; (i <= 40) && (input_buffer[i] != '\0'); i++) {
        msg_buf[140 + i] = input_buffer[i];
    }

    printf(">: Welcome, %s", &msg_buf[140]);
}

void set_msg(char *msg_buf) 
{
    char input_buffer[1024];
    memset(input_buffer, 0, sizeof(input_buffer));

    puts(">: Msg @Unix-Dude");
    printf(">>: ");
    fgets(input_buffer, 1024, stdin);

    int max_len = *(int *)&msg_buf[180];
    strncpy(msg_buf, input_buffer, (size_t)max_len);
}

//Il faut voir le buffer un peu comme une struct.
//[140 - input][40 - username][max_len - 4]

void secret_backdoor(void)

{
  char local_88 [128];
  
  fgets(local_88,0x80, stdin);
  system(local_88);
  return;
}
