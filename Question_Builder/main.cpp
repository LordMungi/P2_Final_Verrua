#include <iostream>
#include <fstream>

using namespace std;

struct TriviaQuestion
{
	char question[64];
	char answers[4][16];
	int correctAnswer;
};

const string FILE_NAME = "question_5.ask";

void main()
{
	ofstream outputStream;

	TriviaQuestion writeQuestion{};
	strcpy_s(writeQuestion.question, "Which is the real name of Dr Eggman?");
	strcpy_s(writeQuestion.answers[0], "Gerald Robotnik");
	strcpy_s(writeQuestion.answers[1], "Ivo Robotnik");
	strcpy_s(writeQuestion.answers[2], "Dr Pingas");
	strcpy_s(writeQuestion.answers[3], "Dr Eggman");
	writeQuestion.correctAnswer = 1;

	try
	{
		outputStream.open(FILE_NAME, ios::out | ios::binary);
		if (!outputStream.good())
			throw runtime_error("Couldn't open file for writing!");

		outputStream.write((char*)&writeQuestion, sizeof(TriviaQuestion));
		outputStream.close();

		ifstream inputStream;
		TriviaQuestion question;

		inputStream.open(FILE_NAME, ios::in | ios::binary);
		if (!inputStream.good())
			throw runtime_error("Couldn't open file for reading!");

		inputStream.read((char*)&question, sizeof(TriviaQuestion));
		inputStream.close();

		cout << "\n";
		cout << "\tFILE WRITTEN SUCCESSFULLY AT " << FILE_NAME << ":\n";
		cout << "\t" << question.question << "\n";
		cout << "\n";
		for (int i = 0; i < 4; i++)
		{
			cout << "\t" << (i == question.correctAnswer ? "+" : "-") << " ";
			cout << question.answers[i] << "\n";
		}
	}
	catch (const exception& e)
	{
		cerr << "\nError: " << e.what() << "\n";
	}

}