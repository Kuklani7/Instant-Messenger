
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "serialize.h"

/* Pack the user input provided in input into the appropriate message
 * type in the space provided by packed.  You can assume that input is a
 * NUL-terminated string, and that packed is a buffer of size
 * PACKET_SIZE.
 *
 * Returns the packet type for valid input, or -1 for invalid input.
 */
int pack(void *packed, char *input){
    if(packed==NULL){
        return -1;
    }
    if(input==NULL){
        return -1;
    }
    int length=0;
    while(input[length]!='\0'){
        length+=1;
    }
    bool data=false;
    if(length==6 && input[0]=='/' && input[1]=='s' && input[2]=='t' && input[3]=='a' && input[4]=='t' && input[5]=='s'){
        data=true;
    }
    if(length>6 && input[0]=='/' && input[1]=='s' && input[2]=='t' && input[3]=='a' && input[4]=='t' && input[5]=='s'){
        return -1;
     }
    if(data){
        int *typer=(int*)packed;
        *typer=STATISTICS;
        packed+=sizeof(int);
        char ubit[9]="rachitta";
        for(int j=0;j<8;j++){
            char *ubitter=(char*)packed;
            *ubitter=ubit[j];
             packed+=sizeof(char);
         }
        for(int k=0;k<NAME_SIZE-8;k++){
            char *setter=(char*)packed;
            *setter='\0';
            packed+=sizeof(char);
         }
        return STATISTICS;
    }
    bool hail=false;
    if(length==1 && input[0]=='@'){
        return -1;
    }
    if(length>1 && input[0]=='@' && input[1]==' '){
        return -1;
    }
    if(length>1 && input[0]=='@' && input[1]!=' '){
        hail=true;
    }
    bool spacer=false;
    if(hail){
        size_t counter=0;
        for(size_t aa=1;input[aa]!='\0';aa++){
            if(input[aa]==' '){
                spacer=true;
                break;
            }
            counter++;
        }
        if(!spacer){
            return -1;
        }
        if(counter>NAME_SIZE){
            return -1;
        }
        bool inf_spaces=true;
        size_t counter_2=0;
        for(size_t next_index=counter+1;input[next_index]!='\0';next_index++){
            if(input[next_index]!=' '){
                inf_spaces=false;
                break;
            }
            counter_2++;
        }
        if(inf_spaces){
            return -1;
        }
        size_t counter_3=0;
        for(size_t another=counter+counter_2+1;input[another]!='\0';another++){
            counter_3++;
        }
        if(counter_3==0){
            return -1;
        }
        if(counter+counter_3>MAX_MESSAGE_SIZE){
            return -1;
        }
        int *typer=(int*)packed;
        *typer=LABELED;
        packed+=sizeof(int);
        char ubit[9]="rachitta";
        for(int j=0;j<8;j++){
            char *ubitter=(char*)packed;
            *ubitter=ubit[j];
             packed+=sizeof(char);
         }
        for(int k=0;k<NAME_SIZE-8;k++){
            char *setter=(char*)packed;
            *setter='\0';
            packed+=sizeof(char);
         }
        size_t *mes=(size_t*)packed;
        *mes=counter_3;
        packed+=sizeof(size_t);
        size_t *tar=(size_t*)packed;
        *tar=counter;
        packed+=sizeof(size_t);
        size_t *t=(size_t*)packed;
        *t=0;
        packed+=sizeof(size_t);
        for(int j=counter+counter_2+1;j<counter+counter_2+counter_3+1;j++){
            char *ch=(char*)packed;
            *ch=input[j];
            packed+=sizeof(char);
        }
        for(int i=1;i<counter+1;i++){
            char *ch=(char*)packed;
            *ch=input[i];
            packed+=sizeof(char);
        }
        return LABELED;
    }
    bool part_1_status=false;
    if(length==3 && input[0]=='/' && input[1]=='m' && input[2]=='e'){
        return -1;
    }
    if(length>4){     
    if(input[0]=='/' && input[1]=='m' && input[2]=='e' && input[3]==' '){
        part_1_status=true;
     }
    if(input[0]=='/' && input[1]=='m' && input[2]=='e' && input[3]!=' '){
        return -1;
     }

   }
    if(part_1_status && length==4){
         return -1;
     }
    if(part_1_status){
        if(input[4]=='\0'){
            return -1;
        }
        int i=4;
        bool all_spaces=true;
        while(input[i]!='\0'){
            if(input[i]!=' '){
                all_spaces=false;
                break;
            }
            i++;
        }
        if(all_spaces==true){
            return -1;
        }
        else{
            size_t count=0;
            int holding=i;
            while(input[i]!='\0'){
                count++;
                i++;
            }
            if(count>MAX_MESSAGE_SIZE){
                return -1;
            }
            int *type=(int*)packed;
            *type=STATUS;
            packed+=sizeof(int);
            char ubit[9]="rachitta";
            for(int j=0;j<8;j++){
                char *ubitter=(char*)packed;
                *ubitter=ubit[j];
                packed+=sizeof(char);
            }
            for(int k=0;k<NAME_SIZE-8;k++){
                char *setter=(char*)packed;
                *setter='\0';
                packed+=sizeof(char);
            }
            size_t *counter=(size_t*)packed;
            *counter=count;
            packed+=sizeof(size_t);
            size_t *term=(size_t*)packed;
            *term=0;
            packed+=sizeof(size_t);
            while(input[holding]!='\0'){
                char *cch=(char*)packed;
                *cch=input[holding];
                packed+=sizeof(char);
                holding++;
            }
            return STATUS;
        }
    }
        bool spacers=true;
        size_t count=0;
        for(size_t j=0;input[j]!='\0';j++){
            if(input[j]!=' '){
                spacers=false;
            }
            count++;
        }
        if(spacers){
            return -1;
        }
        if(count>MAX_MESSAGE_SIZE){
            return -1;
        }
        int *typer=(int*)packed;
        *typer=MESSAGE;
        packed+=sizeof(int);
        char ubit[9]="rachitta";
        for(int j=0;j<8;j++){
            char *ubitter=(char*)packed;
            *ubitter=ubit[j];
             packed+=sizeof(char);
         }
        for(int k=0;k<NAME_SIZE-8;k++){
                char *setter=(char*)packed;
                *setter='\0';
                packed+=sizeof(char);
            }
        size_t *mes=(size_t*)packed;
        *mes=count;
        packed+=sizeof(size_t);
        size_t *mes_1=(size_t*)packed;
        *mes_1=0;
        packed+=sizeof(size_t);
        for(int i=0;i<count;i++){
            char *ch=(char*)packed;
            *ch=input[i];
            packed+=sizeof(char);
        }
        return MESSAGE;
    }

/* Create a refresh packet for the given message ID.  You can assume
 * that packed is a buffer of size PACKET_SIZE.
 *
 * You should start by implementing this method!
 *
 * Returns the packet type.
 */
int pack_refresh(void *packed, int message_id) {
    if(packed==NULL){
        return -1;
    }
    int *num=(int*)packed;
    *num=REFRESH;
    packed+=sizeof(int);
    char ubit[9]="rachitta";
    for(int j=0;j<8;j++){
        char *ubitter=(char*)packed;
        *ubitter=ubit[j];
        packed+=sizeof(char);
       }
    for(int k=0;k<NAME_SIZE-8;k++){
        char *setter=(char*)packed;
        *setter='\0';
        packed+=sizeof(char);
      }
    int *id=(int*)packed;
    *id=message_id;
    packed+=sizeof(int);
    return REFRESH;
}
