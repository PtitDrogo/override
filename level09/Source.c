#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char message_body[140];
    char padding[40];
    int max_msg_len;
    char username[41];
} UserMessage;

void handle_msg(void);
void set_username(UserMessage *msg_struct);
void set_msg(UserMessage *msg_struct);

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
    UserMessage msg;

    memset(msg.padding, 0, sizeof(msg.padding));
    msg.max_msg_len = 140; 

    set_username(&msg);
    set_msg(&msg);
    
    puts(">: Msg sent!");
}

void set_username(UserMessage *msg_struct) 
{
    char input_buffer[140];
    
    memset(input_buffer, 0, sizeof(input_buffer));

    puts(">: Enter your username");
    printf(">>: ");
    fgets(input_buffer, 128, stdin);

    for (int i = 0; (i < 41) && (input_buffer[i] != '\0'); i++) {
        msg_struct->username[i] = input_buffer[i];
    }

    printf(">: Welcome, %s", msg_struct->username);
}

void set_msg(UserMessage *msg_struct) 
{
    char input_buffer[1024];
    
    memset(input_buffer, 0, sizeof(input_buffer));

    puts(">: Msg @Unix-Dude");
    printf(">>: ");
    fgets(input_buffer, 1024, stdin);

    strncpy(msg_struct->message_body, input_buffer, (size_t)msg_struct->max_msg_len);
}