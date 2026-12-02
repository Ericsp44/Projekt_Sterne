#include "mq.h"

void open_mq(mq* mq_struct, int sender)
{
    if(sender)
    {
        mq_struct->message_queue = mq_open(mq_struct->name, O_WRONLY | O_CREAT, 0644, &attr);
    } else {
        mq_struct->message_queue = mq_open(mq_struct->name, O_RDONLY);
    }
}

void close_mq(mq* message_queue)
{
    mq_close(message_queue->message_queue);
}

void send_msg(mq* message_queue, mq_message* message)
{
    open_mq(message_queue, 1);

    if(message->msg_prio > MAX_MESSAEG_PRIO){message->msg_prio = MAX_MESSAEG_PRIO;}

    if (mq_send(message_queue->message_queue, message->msg, message->msg_len, message->msg_prio) == -1) {
            perror("mq_send");
        }

    close_mq(message_queue);
}

mq_message* get_msg(mq* message_queue, mq_message* message)
{
    open_mq(message_queue, 0);

    mq_receive(message_queue->message_queue, message->msg, message->msg_len, &message->msg_prio);
    
    close_mq(message_queue);
    return message;
}