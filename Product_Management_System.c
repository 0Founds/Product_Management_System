#include <stdio.h>
#include <ctype.h>
#include <string.h>
#define PRODUCT_COUNT 3
#define NAME_SIZE 50
#define HIGH_PRICE 100.0f
#define CRITICAL_QUANTITY 5
typedef struct{
    char name[NAME_SIZE];
    float price;
    int quantity;
}Product;
int name_empty(const char name[]){
    for(int i=0;name[i]!='\0';i++){
        if(!isspace((unsigned char)name[i])){
            return 0;
        }
    }
    return 1;
}
void clear_line(void){
    int character;
    while((character=getchar())!='\n'&&character!=EOF);
}
void to_upper(char text[]){
    for(int i=0;text[i]!='\0';i++){
        text[i]=(char)toupper((unsigned char)text[i]);
    }
}
void read_product(Product *product,int number){
    do{
        printf("Enter product name %d: ",number);
        fgets(product->name,NAME_SIZE,stdin);
        int has_new_line=0;
        for(int i=0;product->name[i]!='\0';i++){
            if(product->name[i]=='\n'){
                product->name[i]='\0';
                has_new_line=1;
                break;
            }
        }
        if(!has_new_line){
            clear_line();
        }
        if(name_empty(product->name)){
            printf("The name cannot be empty\n");
        }
    }while(name_empty(product->name));
    do{
        printf("Enter product price %d: ",number);
        while(scanf("%f",&product->price)!=1){
            printf("Invalid value Enter the price again: ");
            clear_line();
        }
        clear_line();
        if(product->price<0.0f){
            printf("The price cannot be negative\n");
        }
    }while(product->price<0.0f);
    do{
        printf("Enter product quantity %d: ",number);
        while(scanf("%d",&product->quantity)!=1){
            printf("Invalid value Enter the quantity again: ");
            clear_line();
        }
        clear_line();
        if(product->quantity<0){
            printf("The quantity cannot be negative\n");
        }
    }while(product->quantity<0);
}
void show_product(const Product *product){
    float total_value=product->price*product->quantity;
    printf("\nProduct: %s\n",product->name);
    printf("Total stock value: $ %.2f\n",total_value);
    printf("Critical stock: %s\n",
           product->quantity<CRITICAL_QUANTITY?"Yes":"No");
    printf("High price: %s\n",
           product->price>HIGH_PRICE?"Yes":"No");
}
float calculate_average_price(const Product products[]){
    float sum=0.0f;
    for(int i=0;i<PRODUCT_COUNT;i++){
        sum+=products[i].price;
    }
    return sum/PRODUCT_COUNT;
}
void show_critical_products(const Product products[]){
    int found=0;
    printf("\nCritical stock products:\n");
    for(int i=0;i<PRODUCT_COUNT;i++){
        if(products[i].quantity<CRITICAL_QUANTITY){
            show_product(&products[i]);
            found=1;
        }
    }
    if(!found){
        printf("No critical stock products found\n");
    }
}
void search_product(const Product products[]){
    char search[NAME_SIZE];
    printf("Enter product name to search: ");
    fgets(search,NAME_SIZE,stdin);
    search[strcspn(search,"\n")]='\0';
    to_upper(search);
    for(int i=0;i<PRODUCT_COUNT;i++){
        if(strstr(products[i].name,search)!=NULL){
            show_product(&products[i]);
            return;
        }
    }
    printf("Product not found\n");
}
void show_menu(void){
    printf("\n===== Product Management System =====\n");
    printf("1 - Register products\n");
    printf("2 - Show all products\n");
    printf("3 - Show average price\n");
    printf("4 - Show critical stock products\n");
    printf("5 - Search product\n");
    printf("0 - Exit\n");
    printf("Choose an option: ");
}
int main(void){
    Product products[PRODUCT_COUNT];
    int registered=0;
    int option;
    do{
        show_menu();
        while(scanf("%d",&option)!=1){
            printf("Invalid option Try again: ");
            clear_line();
        }
        clear_line();
        switch(option){
            case 1:
                for(int i=0;i<PRODUCT_COUNT;i++){
                    read_product(&products[i],i+1);
                    to_upper(products[i].name);
                }
                registered=1;
                printf("\nProducts registered successfully\n");
                break;
            case 2:
                if(!registered){
                    printf("\nRegister the products first\n");
                }else{
                    for(int i=0;i<PRODUCT_COUNT;i++){
                        show_product(&products[i]);
                    }
                }
                break;
            case 3:
                if(!registered){
                    printf("\nRegister the products first\n");
                }else{
                    printf("\nAverage product price: $ %.2f\n",
                           calculate_average_price(products));
                }
                break;
            case 4:
                if(!registered){
                    printf("\nRegister the products first\n");
                }else{
                    show_critical_products(products);
                }
                break;
            case 5:
                if(!registered){
                    printf("\nRegister the products first\n");
                }else{
                    search_product(products);
                }
                break;
            case 0:
                printf("\nGoodbye!\n");
                break;
            default:
                printf("\nInvalid option\n");
        }
    }while(option!=0);
    return 0;
}
