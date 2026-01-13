/*
struct ArrayList{
    void* array;
    int length;
    void (*init_arr)(struct ArrayList*, int, int) ;
    void (*destroy)(struct ArrayList*);
};

void initialize(struct ArrayList* parr, int len, int type){
    if (type == 1)
        parr->array = malloc(len * (sizeof(int)));
    else parr->array = malloc(len * (sizeof(float)));
}

void destroy_arr(struct ArrayList* parr){
    if (parr->array != NULL){
        free(parr->array);
        parr->array = NULL;
    }
}

int main(){

    struct ArrayList arr;
    arr.init_arr = initialize;
    arr.init_arr(&arr, 10, 1);

}
*/


struct Elem{
    void* data;
};

struct ArrayList{
    struct Elem* array;
    // Call init to intialize every element in the the array
    void (*init_arr)(struct ArrayList* arrList, int length, int type);
    void (*destroy)(struct ArrayList* arrList);
}; 

void init_int(struct Elem** p){
    (*p)->data = malloc(sizeof(int));
}

void init_float(struct Elem** p){
    (*p)->data = malloc(sizeof(float));
}

void initialize(struct ArrayList* parr, int len, void (*init)(struct Elem*)){
    parr->array = (struct Elem*)malloc(len * sizeof(struct Elem*));
    for(int i = 0; i < len; i++){
        init(&(parr->array[i]));
    }
}

int main(){

    struct ArrayList arr;
    arr.init_arr = initialize;
    arr.init_arr(&arr, 19, init_int); //init_int makes it type int

}