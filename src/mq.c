#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include "mq.h"

int open_mq(mq *q)
{
    struct mq_attr attr = {
        .mq_maxmsg  = MQ_MAXMSG,
        .mq_msgsize = sizeof(mq_message)
    };
    mq_unlink(q->name);   // Reste eines abgebrochenen Laufs entfernen
    q->message_queue = mq_open(q->name, O_CREAT | O_RDWR, 0600, &attr);
    if (q->message_queue == (mqd_t)-1)
    {
        perror("mq_open");
        return -1;
    }
    return 0;
}

void close_mq(mq *q)  { mq_close(q->message_queue); }
void unlink_mq(mq *q) { mq_unlink(q->name); }

int send_msg(mq *q, const mq_message *msg)
{
    while (mq_send(q->message_queue, (const char *)msg, sizeof(*msg),
                   (unsigned)msg->type) == -1)   // Typ = Priorität
    {
        if (errno == EINTR) continue;
        perror("mq_send");
        return -1;
    }
    return 0;
}

int get_msg(mq *q, mq_message *msg)
{
    while (mq_receive(q->message_queue, (char *)msg, sizeof(*msg), NULL) == -1)
    {
        if (errno == EINTR) continue;
        perror("mq_receive");
        return -1;
    }
    return 0;
}