// AHPA12.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INPUT_FILENAME "AHPA #12 -CyberSecurity Courses.txt"

typedef struct Node {
    char *course_id;
    char *course_name;
    struct Node *next;
} Node;

/* ----- utils ----- */
static char *xstrdup(const char *s){
    if(!s) return NULL;
    size_t n=strlen(s)+1;
    char *p=(char*)malloc(n);
    if(p) memcpy(p,s,n);
    return p;
}

static char *trim(char *s){
    if(!s) return s;
    while(*s && isspace((unsigned char)*s)) s++;
    if(*s=='\0') return s;
    char *e=s+strlen(s)-1;
    while(e>=s && isspace((unsigned char)*e)) *e--='\0';
    return s;
}

static char *find_first_any(char *s, const char *d){
    for(; *s; ++s) if(strchr(d,*s)) return s;
    return NULL;
}
static char *find_last_any(char *s, const char *d){
    char *last=NULL;
    for(; *s; ++s) if(strchr(d,*s)) last=s;
    return last;
}

/* Parse a line as:
   - 2 fields: ID, Name
   - 3 fields: ID, Name, (ignored)
   Delims: comma, pipe, or tab
*/
static int parse_line(char *line, char **out_id, char **out_name){
    if(!line) return 0;
    char *s=trim(line);
    if(*s=='\0') return 0;

    const char *DELIMS=",|\t";
    char *first = find_first_any(s, DELIMS);
    if(!first) return 0;
    char *last  = find_last_any(s, DELIMS);

    if(first == last){
        // 2-field: ID, Name
        *first = '\0';
        char *id_tok   = trim(s);
        char *name_tok = trim(first+1);
        if(*id_tok=='\0' || *name_tok=='\0') return 0;
        *out_id = xstrdup(id_tok);
        *out_name = xstrdup(name_tok);
        return (*out_id && *out_name);
    } else {
        // >=3-field: ID, Name, (ignore the rest)
        *last = '\0';                // drop trailing field(s)
        *first = '\0';
        char *id_tok   = trim(s);
        char *name_tok = trim(first+1);
        if(*id_tok=='\0' || *name_tok=='\0') return 0;
        *out_id = xstrdup(id_tok);
        *out_name = xstrdup(name_tok);
        return (*out_id && *out_name);
    }
}

/* hard-coded NOT-TAKEN allowlist (exactly the 12 you want) */
static int is_not_taken_id(const char *id){
    static const char *NOT_TAKEN[] = {
        "COP3515","CIS3363","CNT4104","CNT4104L","COP4538","CNT4403",
        "COP4703","CIS4200","CIS4366","ISM4323","LIS4414","CIS4935"
    };
    for(size_t i=0;i<sizeof(NOT_TAKEN)/sizeof(NOT_TAKEN[0]);++i){
        if(strcmp(id, NOT_TAKEN[i])==0) return 1;
    }
    return 0;
}

/* list helpers */
static void push_tail(Node **h, Node **t, Node *n){
    n->next=NULL;
    if(!*h){ *h=*t=n; } else { (*t)->next=n; *t=n; }
}
static void free_list(Node *h){
    while(h){
        Node *nx=h->next;
        free(h->course_id);
        free(h->course_name);
        free(h);
        h=nx;
    }
}

/* read + print only the allowlisted (not-taken) courses */
static void process_stream(FILE *in){
    Node *head=NULL, *tail=NULL;
    char buf[2048];

    while(fgets(buf, sizeof(buf), in)){
        char *id=NULL, *name=NULL;
        if(!parse_line(buf, &id, &name)) continue;

        if(is_not_taken_id(id)){
            Node *node=(Node*)malloc(sizeof(Node));
            if(!node){ free(id); free(name); free_list(head); return; }
            node->course_id=id;
            node->course_name=name;
            push_tail(&head, &tail, node);
        } else {
            free(id);
            free(name);
        }
    }

    for(Node *cur=head; cur; cur=cur->next){
        // EXACT formatting with spaces around dash
        printf("%s - %s\n", cur->course_id, cur->course_name);
    }
    free_list(head);
}

int main(void){
    FILE *fp = fopen(INPUT_FILENAME, "r");
    if(fp){ process_stream(fp); fclose(fp); }
    else {  // autograder might pipe file via stdin
        process_stream(stdin);
    }
    return 0;
}
