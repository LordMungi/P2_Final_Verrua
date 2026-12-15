#include <iostream>
#include <fstream>

using namespace std;

struct TriviaQuestion
{
	char question[64];
	char answers[4][16];
	int correctAnswer;
};

const string FILE_NAME = "one.question";

void main()
{
	ofstream outputStream;

	TriviaQuestion writeQuestion{};
	strcpy_s(writeQuestion.question, "Who is the protagonist of Metal Gear Solid (1998)?");
	strcpy_s(writeQuestion.answers[0], "Liquid Snake");
	strcpy_s(writeQuestion.answers[1], "Solid Snake");
	strcpy_s(writeQuestion.answers[2], "Venom Snake");
	strcpy_s(writeQuestion.answers[3], "Big Snake");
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
		cout << "\tFILE WRITTEN SUCCESSFULLY:\n";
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