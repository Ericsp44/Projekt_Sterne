#ifndef MQ_H
#define MQ_H

#define MAX_MESSAEG_PRIO 10

#include <stdio.h>
#include <mqueue.h>
#include <string.h>

static const struct mq_attr attr = {
    .mq_maxmsg  = 3,
    .mq_msgsize = 256
};

typedef struct {
    const char* name;
    mqd_t message_queue;
} mq;

typedef struct {
    char msg[8*8];
    int msg_len;
    unsigned int msg_prio;
} mq_message;


void open_mq(mq* mq_struct, int sender);
void close_mq(mq* message_queue);
void send_msg(mq* message_queue, mq_message* message);
mq_message* get_msg(mq* message_queue, mq_message* message);


#endif