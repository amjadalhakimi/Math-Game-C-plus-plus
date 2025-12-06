#include<iostream>
using namespace std;

enum enQuestionLevel {EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4};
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

struct stQuestion
{
    int number1 = 0;
    int number2 = 0;
    enOperationType operationType;
    enQuestionLevel questionLevel;
    int correctAnswer = 0;
    int playerAnswer = 0;
    bool answerResult = false;
};


struct stQuiz
{
    stQuestion questionList[100];
    short numberOfQuestions = 0;
    enQuestionLevel QuestionLevel;
    enOperationType OpType;
    short numberOfWrongAnswers = 0;
    short numberOfRightAnswers = 0;
    bool isPassed = false;
};

short ReadHowManyQuestions(){
    short numberOfQuestions = 0;
    do{
        cout<<"How many questions do you want to answer?: ";
        numberOfQuestions = validateNumber();

    }while(numberOfQuestions < 1 || numberOfQuestions >10);
    return numberOfQuestions;
}

enQuestionLevel ReadQuestionLevel(){
    short questionLevel = 0;
    do{
        cout<<"Enter Questions Level: [1] Easy, [2] Med, [3] Hard, [4] Mix?: ";
        questionLevel = validateNumber();

    }while(questionLevel < 1 || questionLevel > 4);

    return (enQuestionLevel) questionLevel;
}

enOperationType ReadOperationType(){
    short operationType = 0;
    do{
        cout<<"Enter operation type: [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix?: ";
        operationType = validateNumber();
    }while(operationType < 1 || operationType > 5);

    return (enOperationType) operationType;
}

int randomNumber(int from, int to){
	
		return rand() % (to - from + 1) + from;
}

enOperationType GetRandomOperationType(){

    return (enOperationType) randomNumber(1,4);
}

int SimpleCalculator(int num1, int num2, enOperationType opType){
        	
	switch (opType){
		case enOperationType::Add:
            return num1 + num2;
		case enOperationType::Sub:
            return num1 - num2;
		case enOperationType::Mul:
            return num1 * num2;
		case enOperationType::Div:
            return num1 / num2;

		default:
			return num1 + num2;
	}
	return 0;

}

stQuestion GenerateQuestion(enQuestionLevel questionLevel, enOperationType opType){
    stQuestion question;
    
    if(questionLevel == enQuestionLevel::Mix){
        questionLevel = (enQuestionLevel) randomNumber(1, 3);
    }

    if(opType == enOperationType::MixOp){
        opType = (enOperationType)randomNumber(1,4);
    }

    question.operationType = opType;

    switch (questionLevel)
    {
    case enQuestionLevel::EasyLevel:
        question.number1 = randomNumber(1,10);
        question.number2 = randomNumber(1,10);
        
        question.correctAnswer = SimpleCalculator(question.number1, question.number2, question.operationType);
        question.questionLevel = questionLevel;
        return question;
    case enQuestionLevel::MedLevel:
        question.number1 = randomNumber(10,50);
        question.number2 = randomNumber(10,50);
        
        question.correctAnswer = SimpleCalculator(question.number1, question.number2, question.operationType);
        question.questionLevel = questionLevel;
        return question;
    case enQuestionLevel::HardLevel:
        question.number1 = randomNumber(50,100);
        question.number2 = randomNumber(50,100);
        
        question.correctAnswer = SimpleCalculator(question.number1, question.number2, question.operationType);
        question.questionLevel = questionLevel;
        return question;
    
    default:
        return question;
    }

}

void GenerateQuizQuestions(stQuiz &quiz){
    for(short question = 0; question < quiz.numberOfQuestions; question++){
        quiz.questionList[question] = GenerateQuestion(quiz.QuestionLevel, quiz.OpType);
    }
}
string GetOperationTypeSymbol(enOperationType opType){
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
        return "Mix";
    }
}
void printTheQuestion(stQuiz &quiz, short questionNumber){
    cout<<endl;
    cout<<"\nQuestion ["<<questionNumber + 1<<"/"<<quiz.numberOfQuestions<<"]\n\n";
    cout<<quiz.questionList[questionNumber].number1<<endl;
    cout<<quiz.questionList[questionNumber].number2<<" ";
    cout<<GetOperationTypeSymbol(quiz.questionList[questionNumber].operationType);
    cout<<"\n____________\n";

}

int ReadQuestionAnswer(){

    return validateNumber();
}

void CorrectTheQuestionAnswer(stQuiz &quiz, short questionNumber){
    if(quiz.questionList[questionNumber].playerAnswer != quiz.questionList[questionNumber].correctAnswer){
        quiz.questionList[questionNumber].answerResult = false;
        quiz.numberOfWrongAnswers++;

        cout<<"Wrong Answer :( \n";
        cout<<"The right answer is: ";
        cout<<quiz.questionList[questionNumber].correctAnswer<<endl;
    }else{
        quiz.questionList[questionNumber].answerResult = true;
        quiz.numberOfRightAnswers++;
        cout<<"Right Answer :) \n";
    }
    cout<<endl;

}

void AskAndCorrectQuestionListAnswers(stQuiz &quiz){
    for(short questionNumber = 0; questionNumber<quiz.numberOfQuestions; questionNumber++){

        printTheQuestion(quiz, questionNumber);
        quiz.questionList[questionNumber].playerAnswer = ReadQuestionAnswer();
        CorrectTheQuestionAnswer(quiz, questionNumber);
    }

    quiz.isPassed = (quiz.numberOfRightAnswers >= quiz.numberOfWrongAnswers);

}

string GetFinalResultText(bool passed){
    return (passed)? "Passed :)": "Failed :(";
}

string GetQuestionLevelText(enQuestionLevel questionLevel){
    string arrQuestionLevelText[4] = {"Easy", "Med", "Hard", "Mix"};
    return arrQuestionLevelText[questionLevel - 1];

}

void printQuestionResults(stQuiz quiz){
    cout<<"\n____________________________\n\n";
    cout<<"Final Result is: "<<GetFinalResultText(quiz.isPassed);
    cout<<"\n____________________________\n\n";

    cout << "Number of Questions: " << quiz.numberOfQuestions << endl;
    cout << "Questions Level    : " << GetQuestionLevelText(quiz.QuestionLevel) << endl;
    cout << "Operation Type     : " <<GetOperationTypeSymbol(quiz.OpType) << endl;
    cout << "Number of Right answers: "<< quiz.numberOfRightAnswers<<endl;
    cout << "Number of Wrong answers: "<< quiz.numberOfWrongAnswers<<endl;
    cout << "_____________________________\n";
}

void playMathGame(){
    stQuiz quiz;
    
    quiz.numberOfQuestions = ReadHowManyQuestions();
    quiz.QuestionLevel = ReadQuestionLevel();
    quiz.OpType = ReadOperationType();

    GenerateQuizQuestions(quiz);

    AskAndCorrectQuestionListAnswers(quiz);

    printQuestionResults(quiz);


}
void resetScreen(){
    system("cls");
    system("color 0F");
}

void startGame(){
    char playAgain = 'Y';
    do{
        
        resetScreen();
        playMathGame();

        cout<<"Do you want to play again(Y,N): ";
        cin>>playAgain;

    }while(playAgain == 'Y' || playAgain == 'y');
}

int main(){
    srand((unsigned) time(NULL));
    startGame();

    return 0;
}