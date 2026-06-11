#include <stdio.h>
#define NUMBER 0
#define MAXOP 100
#include <stdlib.h>
#include <ctype.h>
int getop(char s[]);
double push(double i);
double pop();
int getch();
void ungetch();
double peek();
int c;
int curr = 0;
int main(){
	int type; 
	double op2, op1;
	char s[MAXOP];
	while((type = getop(s)) != EOF){
		switch(type){
			case NUMBER:
				push(atof(s));
				break;
			case '+':
				push(pop() + pop());
				break;
			case '-':
				op2 = pop();
				push(pop()-op2);
				break;
			case '/':
				op2 = pop();
				push(pop() / op2);
				break;
			case '*':
				push(pop() * pop());
				break;
			case '%':
				op2 = pop();
				push((int)pop() % (int)op2);
				break;
			case '\n':
				if(curr > 0)
					printf("%f\n", pop());
				break;	
			case 'p':
				printf("%f\n", peek());
				break;	
		
			case 's':
				if(curr>=2){  
					op2 = pop();
					op1 = pop();
					push(op2);	
					push(op1);
					break;
		  	}
			default:
				if(type != ' ')
					printf("unknown command, try again\n");
	}

}

}


int getop(char s[]){
	int i = 0;
	s[i] = c = getch();
	if(!isdigit(s[i]) && s[i] != '-') return c;
	while(isdigit(s[++i] = c = getch()));
	if(c == '.')	
		while(isdigit(s[++i] = c = getch()));
	s[i] = '\0';
	if(c != EOF) ungetch();
	return NUMBER;
}


char buffer[MAXOP];
int idx = 0;

int getch(){
	return idx > 0 ? buffer[--idx] : getchar();

}
void ungetch(){
	if(idx>= MAXOP){
		printf("Too many operands");
}
	else{
		buffer[idx++] = c;

}	

}


double val[MAXOP];

double push(double i){
	if(curr>=MAXOP) printf("Too many operands");
	else{
		val[curr++] = i;
	}

}
double pop(){
	if(curr>0) return val[--curr];
	else{
		printf("idx cant be below 0");
		return 0.0;
	}
}
double peek(){
	if(curr > 0) return val[curr-1];
	printf("idx cant be below 0");
	return 0.0;
}
