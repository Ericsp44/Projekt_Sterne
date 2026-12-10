#ifndef MQ_H
#define MQ_H

#include <stdio.h>
#include <mqueue.h>
#include "job.h"

#define MQ_MAXMSG 10

typedef job_t mq_message;

typedef struct {
    const char *name;
    mqd_t message_queue;
} mq;

int  open_mq(mq *q);                           // 0 = ok, -1 = Fehler
void close_mq(mq *q);
void unlink_mq(mq *q);
int  send_msg(mq *q, const mq_message *msg);   // 0 = ok, -1 = Fehler
int  get_msg(mq *q, mq_message *msg);          // blockiert; 0 = ok, -1 = Fehler

#endif