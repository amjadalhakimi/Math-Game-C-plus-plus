#include<iostream>
using namespace std;

enum enQuestionLevel {Easy = 1, Med = 2, Hard = 3, MixQ = 4 };
enum enOperationType {Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5};

int validateNumber(){
    int num; 
    cin>>num;
    while(cin.fail()){
        cin.clear();
        cin.ignore(1000, '\n');
        
        cout<<"Invalid number please enter a number: ";
        cin>>num;
    }
    return num;
}

int readPositiveNumber(string message, int min, int max = 100){
	
	int num = 0;
	while (num < min || num > max){
		cout<<message;
		num = validateNumber();
	}
	
	return num;
}


int randomNumber(int from, int to){
	
		return rand() % (to - from + 1) + from;
}

enQuestionLevel getQuestionLevel(short QLevel){
	switch (QLevel)
	{
	case enQuestionLevel::Easy:
		return enQuestionLevel::Easy;
	case enQuestionLevel::Med:
		return enQuestionLevel::Med;
	case enQuestionLevel::Hard:
		return enQuestionLevel::Hard;
	
	default:
		return (enQuestionLevel) randomNumber(1, 3);
	}
}

enOperationType getOperationType(short opType){
	switch (opType)
	{
	case enOperationType::Add:
		return enOperationType::Add;
	case enOperationType::Sub:
		return enOperationType::Sub;
	case enOperationType::Mul:
		return enOperationType::Mul;
	case enOperationType::Div:
		return enOperationType::Div;
	
	default:
		return (enOperationType) randomNumber(1, 4);
	}
}

int getNumber(short QLevel){

	if(QLevel == enQuestionLevel::MixQ){
		QLevel = (enQuestionLevel) randomNumber(1, 3);
	}

	switch (QLevel)
	{
	case enQuestionLevel::Easy:
		return randomNumber(1, 10);
	case enQuestionLevel::Med:
		return randomNumber(10, 99);
	case enQuestionLevel::Hard:
		return randomNumber(100, 999);
	default:
		return -1;
	}
}

string getOperationText(short opType){

	switch (opType)
	{
	case enOperationType::Add:
		return "+";
	case enOperationType::Sub:
		return "-";
	case enOperationType::Mul:
		return "*";
	case enOperationType::Div:
		return "/";
	default:
		return "";
	}
}

string getOperationString(short opType){

	switch (opType)
	{
	case enOperationType::Add:
		return "Add";
	case enOperationType::Sub:
		return "Sub";
	case enOperationType::Mul:
		return "Mul";
	case enOperationType::Div:
		return "Dev";
	default:
		return "Mix";
	}
}

string getQuestionLevelText(short QLevel){
	switch (QLevel)
	{
	case enQuestionLevel::Easy:
		return "Easy";
	case enQuestionLevel::Med:
		return "Med";
	case enQuestionLevel::Hard:
		return "Hard";
	
	default:
		return "Mix";
	}
}

int getResult(short firstNumber, short secondNumber, short operation){
	switch (operation)
	{
	case enOperationType::Add:
		return firstNumber + secondNumber;
	case enOperationType::Sub:
		return firstNumber - secondNumber;
	case enOperationType::Mul:
		return firstNumber * secondNumber;
	case enOperationType::Div:
		return firstNumber / secondNumber;
	
	default:
		return -1;
	}
}

string checkAnswer(short firstNumber, short secondNumber, short operation, int userAnswer, short &correctAnswers){
	int rightAnswer = getResult(firstNumber, secondNumber, operation);
	if(userAnswer == rightAnswer){
		correctAnswers++;
		return "Right answer :)";
	}else{
		return "Wrong answer :(\nThe right answer is: " + to_string(rightAnswer);
	}
}

string getFinalResult(short numberOfQ, short correctAnswers){
	if(correctAnswers >= float(numberOfQ)/2){
		return "Passed :)";
	}else{
		return "Failed :(";
	}
}

void printFinalResult(short numberOfQ, short Qlevel, short opType, short correctAnswers){

	cout<<"_______________________________\n\n";
	cout<<"Final result is: "<<getFinalResult(numberOfQ, correctAnswers)<<endl;
	cout<<"_______________________________\n\n";
	cout<<"Number of questions: "<<numberOfQ<<endl;
	cout<<"Question level     : "<<getQuestionLevelText(Qlevel)<<endl;
	cout<<"Operation Type: "<<getOperationString(opType)<<endl;
	cout<<"Number of correct answers: "<<correctAnswers<<endl;
	cout<<"Number of wrong answers: "<<numberOfQ - correctAnswers<<endl;
}

void getQuestions(short numberOfQ, short QLevel, short opType){

	short firstNumber = 0, secondNumber = 0, userAnswer = 0, correctAnswers = 0;
	enOperationType operation = enOperationType::Add;
	enQuestionLevel level = enQuestionLevel::Easy;

	for(int i=1; i<=numberOfQ; i++){
		operation = getOperationType(opType);
		level = getQuestionLevel(QLevel);
		firstNumber = getNumber(QLevel);
		secondNumber = getNumber(QLevel);
		cout<<"Question ["<<i<<"/"<<numberOfQ<<"]"<<endl;
		cout<<firstNumber<<endl;
		cout<<secondNumber<<" "<<getOperationText(operation)<<endl;
		cout<<"__________"<<endl;
		
		userAnswer = validateNumber();
		cout<<checkAnswer(firstNumber, secondNumber, operation, userAnswer, correctAnswers)<<endl;
	}

	printFinalResult(numberOfQ, QLevel, opType, correctAnswers);
}

void startGame(){
	char playAgain = 'Y';

	while (playAgain == 'Y' || playAgain == 'y'){
		short numberOfQ = readPositiveNumber("How many question do you want to answer: ",1);
		short QLevel =  readPositiveNumber("Enter Questions Level: [1] Easy, [2] Med, [3] Hard, [4] Mix?: ", 1, 4);
		short opType = readPositiveNumber("Enter operation type: [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix?: ", 1, 5);
		
		getQuestions(numberOfQ, QLevel, opType);	
		cout<<"Do you want to play again [Y,N]: ";
		cin>>playAgain;
	}
}

int main(){
	srand((unsigned)time(NULL));

	startGame();
	
    return 0;
}