#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "serialize.h"

/* Unpack the given packet into the buffer message.  You can assume
 * that packed points to a packet buffer large enough to hold the
 * packet described therein, but you cannot assume that the packet is
 * otherwise valid.  You can assume that message points to a character
 * buffer large enough to store the unpacked packet, if it is a valid
 * packet.
 *
 * Returns the packet type that was unpacked, or -1 if it is invalid.
 */
int unpack(char *message, void *packed) {
    if(packed==NULL){
        return -1;
    }
    int num=*(int*)packed;
    if(num==STATUS){
        packed+=sizeof(int);
        int counter=0;
        char ch=*(char*)packed;
        while(ch!='\0' && counter<NAME_SIZE){
            message[counter]=ch;
            packed+=sizeof(char);
            counter++;
            ch=*(char*)packed;
        }
        int remain=NAME_SIZE-counter;
        packed+=remain;
        message[counter]=' ';
        int nexter=counter+1;
        size_t len=*(size_t*)packed;
        packed+=sizeof(size_t);
        packed+=sizeof(size_t);
        for(;len>0;len--){
            char ch=*(char*)packed;
            message[nexter]=ch;
            packed+=sizeof(char);
            nexter++;
        }
        message[nexter]='\0';
    }
    if(num==LABELED){
        packed+=sizeof(int);   
        int counter=0;
        char ch=*(char*)packed;
        while(ch!='\0' && counter<NAME_SIZE){
            message[counter]=ch;
            packed+=sizeof(char);
            counter++;
            ch=*(char*)packed;
        }
        int remain=NAME_SIZE-counter;
        packed+=remain;
        message[counter]=':';
        message[counter+1]=' ';
        message[counter+2]='@';
        size_t mes=*(size_t*)packed;
        packed+=sizeof(size_t);
        size_t tar=*(size_t*)packed;
        size_t holding=tar;
        packed+=sizeof(size_t);
        packed+=sizeof(size_t);
        packed+=mes;
        int how=counter+3;
        for(;tar>0;tar--){
            char cch=*(char*)packed;
            message[how]=cch;
            packed+=sizeof(char);
            how++;
        }
        message[how]=' ';
        packed-=holding;
        packed-=mes;
        int worker=how+1;
        for(;mes>0;mes--){
            char chh=*(char*)packed;
            message[worker]=chh;
            packed+=sizeof(char);
            worker++;
        }
        message[worker]='\0';
        return LABELED;
    }
    if(num==MESSAGE){
        packed+=sizeof(int);   
        int counter=0;
        char ch=*(char*)packed;
        while(ch!='\0' && counter<NAME_SIZE){
            message[counter]=ch;
            packed+=sizeof(char);
            counter++;
            ch=*(char*)packed;
        }
        int remain=NAME_SIZE-counter;
        packed+=remain;
        message[counter]=':';
        message[counter+1]=' ';
        int how=counter+2;
        size_t sizer=*(size_t*)packed;
        packed+=sizeof(size_t);
        packed+=sizeof(size_t);
        while(sizer!=0){
            char chh=*(char*)packed;
            message[how]=chh;
            packed+=sizeof(char);
            how++;
            sizer--;
        }
        message[how]='\0';
        return MESSAGE;
    }
    if(num==LABELED){
        
    }
    return 0;
}

/* Unpack the given packed packet into the given statistics structure.
 * You can assume that packed points to a packet buffer large enough to
 * hold the statistics packet, but you cannot assume that it is
 * otherwise valid.  You can assume that statistics points to a
 * statistics structure.
 *
 * Returns the packet type that was unpacked, or -1 if it is invalid.
 */
int unpack_statistics(struct statistics *statistics, void *packed) {
    packed+=sizeof(int);
    int counter=0;
    char ch=*(char*)packed;
    while(ch!='\0' && counter<NAME_SIZE){
         statistics->sender[counter]=ch;
         packed+=sizeof(char);
         counter++;
         ch=*(char*)packed;
      }
        statistics->sender[counter]='\0';
        int remain=NAME_SIZE-counter;
        packed+=remain;
        int counter_2=0;
        char chh=*(char*)packed;
        while(chh!='\0' && counter_2<NAME_SIZE){
            statistics->most_active[counter_2]=chh;
            packed+=sizeof(char);
            counter_2++;
            chh=*(char*)packed;
        }
        statistics->most_active[counter_2]='\0';
        int remain_2=NAME_SIZE-counter_2;
        packed+=remain_2;
        statistics->most_active_count=*(int*)packed;
        packed+=sizeof(int);
        statistics->invalid_count=*(long*)packed;
        packed+=sizeof(long);
        statistics->refresh_count=*(long*)packed;
        packed+=sizeof(long);
        statistics->messages_count=*(int*)packed;
        packed+=sizeof(int);
    return STATISTICS;
}
