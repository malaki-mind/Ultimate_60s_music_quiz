#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <random>

using namespace std;

//Maximum possible number of questions in a quiz
const int Q_MAX = 40;
//Number of choices per question
const int A_MAX = 4;
//Size of High Score array
const int SCORES_SIZE = 3;

const int CORRECT = 0;
const int WRONG = -1;

const int START = 0;
const int OPTIONS = 1;

const char AGAIN = 'Y';
const char QUIT = 'N';
const char INVALID = 'I';

//letter array data type to display A, B, C, D in multiple choice
typedef char letter_arr[A_MAX];
//special array for high scores (saved on external doc)
typedef int scores_arr[SCORES_SIZE];
//array of letters for menu options
letter_arr LETTERS = { 'A', 'B', 'C', 'D' };

//enumeration of difficulty levels
const enum DIFFICULTY
{
	EASY = 0,
	MED,
	HARD
};
//scoring factor based on difficulty
const enum SCORING
{
	E_SCORE = 100,
	M_SCORE = 200,
	H_SCORE = 300
};
//grade thresholds
const enum GRADING
{
	A = 90,
	B = 80,
	C = 70,
	D = 60,
	F = 50
};
//enums of possible quiz lengths, determined by subtracting value from Q_MAX
const enum QUIZ_LENGTHS
{
	SHORTEST = 30,
	SHORT = 20,
	LONG = 10,
	LONGEST = 0
};
//High Score array positions
const enum SCORE_POS
{
	FIRST = 0,
	SECOND,
	THIRD
};
//Give user ability to take quiz again with different settings
char again()
{
	string user_input;
	char user_select;
	string invalid_msg = "\nSelect only Y or N\n";

	cout << "\nTry Again?\n"
		<< "Enter Y or N\n";
	do
	{
		cin >> user_input;
		user_select = toupper(user_input[0]);

		switch (user_select)
		{
		case('Y'):
			break;
		case('N'):
			break;
		default:
			cout << invalid_msg;
			user_select = INVALID;
		}
	} while (user_select == INVALID);

	cout << endl;

	return user_select;
}
//Push question strings into a single vector
void question_push(vector<string> &vect, string str)
{
	vect.push_back(str);
}
//Push answer strings into a 2D vector, ie answers[question_num][choice]
void answer_push(vector<vector<string>> &answers, vector<string> &choices, string str)
{
	if (choices.size() < A_MAX-1) 
	{
		choices.push_back(str);
	}
	else
	{
		choices.push_back(str);
		answers.push_back(choices);
		choices.clear();
	}
}
//Function to allow selectable difficulty
void set_difficulty(int &user_difficulty)
{
	string user_input;
	char user_char;
	int difficulty;
	string invalid_msg = "Invalid Input\nEnter only A, B, or C\n";

	cout << "Select Difficulty: \n";
	cout << "A. Easy\nB. Medium\nC. Hard\n\n";

	do
	{
		cout << "Enter Choice:\n";
		cin >> user_input;
		user_char = toupper(user_input[0]);

		switch (user_char)
		{
		case('A'):
			difficulty = EASY;
			break;
		case('B'):
			difficulty = MED;
			break;
		case('C'):
			difficulty = HARD;
			break;
		default:
			user_char = INVALID;
			cout << invalid_msg;
		}

	} while (user_char == INVALID);

	user_difficulty = difficulty;
}

//option to reduce or increase quiz size
void set_quiz_limit(int &q_count) 
{
	string user_input;
	char user_char;
	int limiter, question_count;
	string invalid_msg = "Invalid Input\nEnter only A, B, C, or D\n";

	cout << "How long do you want the quiz?\n";
	cout << "A. 10 questions\nB. 20 questions\nC. 30 questions\nD. 40 questions\n";

	do
	{
		cout << "Enter Choice:\n";
		cin >> user_input;
		user_char = toupper(user_input[0]);

		switch (user_char)
		{
		case('A'):
			limiter = SHORTEST;
			break;
		case('B'):
			limiter = SHORT;
			break;
		case('C'):
			limiter = LONG;
			break;
		case('D'):
			limiter = LONGEST;
			break;
		default:
			user_char = INVALID;
			cout << invalid_msg;
		}

	} while (user_char == INVALID);

	question_count = Q_MAX - limiter;
	cout << endl;
	q_count = question_count;
}
//Main menu input options
int main_menu() 
{
	string user_input;
	char user_char;
	string invalid_msg = "Invalid Input\nEnter only A or B\n";
	int choice;

	cout << "Ultimate 60's Music Quiz\n";
	cout << "A. Start Quiz\nB. Options\n\n";

	do
	{
		cout << "Enter Choice:\n";
		cin >> user_input;
		user_char = toupper(user_input[0]);

		switch (user_char)
		{
		case('A'):
			choice = START;
			break;
		case('B'):		
			choice = OPTIONS;
			break;
		default:
			user_char = INVALID;
			cout << invalid_msg;
		}

	} while (user_char == INVALID);

	return choice;
}
//options menu displays the ways to change difficulty and quiz size
void options_menu(int &difficulty, int &question_count)
{
	string user_input;
	char user_char = ' ';
	char back = 'C';
	string invalid_msg = "Invalid Input\nEnter only A, B, or C\n";

	while (user_char != back)
	{
		cout << "\nSelect Option\n";
		cout << "A. Difficulty\nB. Quiz Length\nC. Back to Main Menu\n\n";

		do
		{
			cout << "Enter Choice:\n";
			cin >> user_input;
			user_char = toupper(user_input[0]);
			cout << endl;
			switch (user_char)
			{
			case('A'):
				set_difficulty(difficulty);
				break;
			case('B'):
				set_quiz_limit(question_count);
				break;
			case('C'):
				break;
			default:
				user_char = INVALID;
				cout << invalid_msg;
			}

		} while (user_char == INVALID);
	}

}
//Create a vector of random numbers
vector<int> random_vect_generator(int max) 
{
	random_device gen;
	uniform_int_distribution<int> random_int(0, max-1);
	vector<int> random_vect;
	int q_num;
	bool found = false;
	//for the maximum number of questions in the quiz...
	for (int i = 0; i < max; i++)
	{
		//assign question number to a randomly generated number
		q_num = random_int(gen);
		//if the vector is not empty...
		if (random_vect.empty() == false)
		{	//for the size of the vector...
			for (int j = 0; j < random_vect.size(); j++)
			{	//check to see if the number exists in the vector
				if (random_vect[j] == q_num) 
				{	//if the number is found...
					found = true;
					//make sure not to start a new iteration
					i--;
					//break inner loop and go on to the next number
					break;
				}
				//otherwise, the number wasn't found
				else { found = false; }
			}
			//if the number isn't found...
			if (found == false)
			{	//push the number into the random number vector
				random_vect.push_back(q_num);
			}
		}
		//if the vector is empty, push the number into the vector
		else { random_vect.push_back(q_num); }
	}
	return random_vect;
}
//Build question / answer key to check answers against
vector<string> answer_key(vector<vector<string>> choices)
{
	vector<string> key;
	
	int q_index, a_index;

	q_index = 0;
	a_index = 0;
	//The answer of each question is by default the first choice in the quiz doc
	while (key.size() < Q_MAX)
	{
		key.push_back(choices[q_index][a_index]);
		q_index++;		
	}
	return key;
}
//Central function to construct array of questions and answers
void quiz_builder(string quiz_file, vector<string> choices, 
	vector<vector<string>> &answers, vector<string> &questions)
{
	bool q_state;
	int count, char_len, a_count;
	string curr_word, q, a;

	count = 0;
	a_count = 0;
	q_state = true;
	char_len = quiz_file.size();
	//while the count is below the char length of the quiz string
	while (count < char_len)
	{	//while the flag is set to the question portion of quiz string
		while (q_state == true)
		{	//if the quiz file char is not a question mark...
			if (quiz_file[count] != '?')
			{	//construct the question string
				curr_word += quiz_file[count];
				//next char in quiz string
				count++;
			}
			//if the question mark has been reached...
			else
			{	//add the question mark to the question string
				curr_word += quiz_file[count];
				//the question is now the current word
				q = curr_word;
				//reset placeholder
				curr_word = "";
				//push the question string into the questions vector
				question_push(questions, q);

				//set question state flag to move forward into the answer state
				q_state = false;
			}
		}
		//while still not at the end of the file, and in the answer state...
		while (q_state == false && count < char_len)
		{	//if the current char is a question mark...
			if (quiz_file[count] == '?')
			{	//continue to the next char
				count++;
			}
			//if the char is not setting a new line...
			if (quiz_file[count] != '\n')
			{	//build the answer choice string
				curr_word += quiz_file[count];
			}
			//as long as the current word examined is not a blank string...
			else if (curr_word != "")
			{	//make the answer choice string the current word
				a = curr_word;
				//reset the current word placeholder
				curr_word = "";
				//push answer choice string into the 2D answer vector
				answer_push(answers, choices, a);
				//since there are 4 choices per question:
				//if there are still more answer choices left
				if (a_count < 3)
				{	//continue in the answer state
					a_count++;
				}
				else
				{	//otherwise, reset the answer choice counter
					a_count = 0;
					//set flag to go back to the question state
					q_state = true;
				}
			}
			//next char in quiz string
			count++;
		}
	}
}
//Prompt user to select their choice in the quiz
int get_answer(vector<string>choices, vector<string> answer_key, int &letter_count, int q_num)
{
	int answer_status;
	string user_input;
	char user_answer;

	enum letter_choices 
	{
		a = 0,
		b,
		c,
		d
	};

	cout << "Enter Answer: \n";

	cin >> user_input;
	user_answer = toupper(user_input[0]);

	switch (user_answer)
	{
	case('A'):
		user_input = choices[a];
		break;
	case('B'):
		user_input = choices[b];
		break;
	case('C'):
		user_input = choices[c];
		break;
	case('D'):
		user_input = choices[d];
		break;
	}

	if (user_input == answer_key[q_num])
	{
		cout << "\nCORRECT!\n";
		answer_status = CORRECT;
	}
	else 
	{
		cout << "\nWRONG!\n"; 
		answer_status = WRONG; 
	}

	letter_count = 0;
	choices.clear();

	cout << endl;

	return answer_status;
}
//Score accumulator function
void give_score(int a_status, int &score, int difficulty, float &tally)
{
	if (a_status == CORRECT)
	{
		switch (difficulty)
		{
		case(EASY):
			score += E_SCORE;
			break;
		case(MED):
			score += M_SCORE;
			break;
		case(HARD):
			score += H_SCORE;
			break;
		}

		tally += 1;
	}
}
//Calcuate grade based on number of correct answers and size of quiz
float update_grade(float tally, float quiz_size) 
{
	float factor = 100;
	float user_grade = (tally / quiz_size) * factor;
	return user_grade;
}
//Displaying both final grade, score, letter grade, and ranking
void display_grade_score(int score, float grade) 
{	
	cout << fixed << setprecision(2) << showpoint;
		
	if (grade < A && grade > F)
	{
		cout << "You received a ";
		if (grade >= C && grade < B)
		{			
			cout << "C\n\n";
		}
		else if (grade >= B)
		{
			cout << "B\n\n";
		}
		else { cout << "D\n\n"; }
	}
	else if (grade >= A) 
	{
		cout << "You received an A\n\n";
	}
	else { cout << "You received an F\n\n"; }

	cout << "Grade: " << grade << "%\n";
	cout << "Score: " << score << "\n";
	cout << "Rank: ";

	if (score < 100) {cout << "Nowhere Man\n\n"; }
	else if (score >= 100 && score < 2000)
	{
		if (score < 1000) 
		{
			cout << "Mr. Pitiful\n\n";
		}
		else { cout << "Born Under a Bad Sign\n\n"; }
	}
	else if (score < 4000) 
	{
		if (score < 3000) 
		{
			cout << "Mellow Yellow\n\n";
		}
		else 
		{
			cout << "Jumpin' Jack Flash\n\n";
		}
	}
	else if (score < 6000)
	{
		if (score < 5000) 
		{
			cout << "Daytripper\n\n";
		}
		else { cout << "Mr. Tambourine Man\n\n"; }
	}
	else if (score < 8000)
	{
		if (score < 7000)
		{
			cout << "Pinball Wizard\n\n";
		}
		else { cout << "Judy Blue Eyes\n\n"; }
	}
	else if (score < 10000)
	{
		if (score < 9000)
		{
			cout << "Wild Thing\n\n";
		}
		else { cout << "Papa Got a Brand New Bag\n\n"; }			
	}
	else { cout << "Voodoo Child\n\n"; }
}
//Main output function that will display questions and answers for the user
//Passes arguments to additional functions
void quiz_display(
	vector<string> questions, vector<vector<string>> answers, 
	vector<vector<int>> a_nums, int q_num, int &d_count,
	int &score, int difficulty, float q_size, float &grade, float &tally)
{
	int l_count = 0;
	int a_status;
	vector<string> curr_choices, a_key;

	a_key = answer_key(answers);

	cout << "Question " << d_count << endl;
	cout << questions[q_num] << endl;

	for (int choice : a_nums[q_num])
	{
		curr_choices.push_back(answers[q_num][choice]);
		cout << LETTERS[l_count] << ". ";
		cout << answers[q_num][choice] << endl;
		l_count++;
	}
	d_count++;
	
	//determining if answer is right or wrong
	a_status = get_answer(curr_choices, a_key, l_count, q_num);
	//If it's right, the tally and score are accumulated
	give_score(a_status, score, difficulty, tally);
	grade = update_grade(tally, q_size);
}
//Check to see if score is a high score
int hi_score_compare(int user_score, int hi_scores[]) 
{
	int hi_score_spot;
	int score_too_low = -1;
	
	if (user_score > hi_scores[SECOND])
	{
		if (user_score > hi_scores[FIRST]) 
		{
			hi_scores[THIRD] = hi_scores[SECOND];
			hi_scores[SECOND] = hi_scores[FIRST];
			hi_score_spot = FIRST;
		}
		else 
		{ 
			hi_scores[THIRD] = hi_scores[SECOND];
			hi_score_spot = SECOND; 
		}
	}
	else if (user_score > hi_scores[THIRD])
	{
		hi_score_spot = THIRD;
	}
	else { hi_score_spot = score_too_low; }

	return hi_score_spot;
}

void display_hi_scores(int hi_scores[])
{
	cout << "\nHIGH SCORES\n";
	for (int i = 0; i < SCORES_SIZE; i++)
	{
		cout << hi_scores[i] << endl;
	}
}

int main() 
{
	//input file for high scores
	ifstream high_scores_in;
	//output file for high scores
	ofstream high_scores_out;
	//Assign quiz documents depending on difficulty
	ifstream easy_data{ "QUIZ_EASY.txt" }, med_data{ "QUIZ_MED.txt" }, hard_data{ "QUIZ_HARD.txt" };
	//Turn quiz documents into a string
	string easy_str{ istreambuf_iterator<char>(easy_data), istreambuf_iterator<char>() };
	string med_str{ istreambuf_iterator<char>(med_data), istreambuf_iterator<char>() };
	string hard_str{ istreambuf_iterator<char>(hard_data), istreambuf_iterator<char>() };
	//depending on difficulty, the doc will be assigned to this variable
	string quiz_doc;
	//Internal high score array
	scores_arr hi_scores;
	//questions vector storing questions to be asked on quiz
	//choices are the multiple choice options
	//a_key is the answer key  to determine if user is correct
	vector<string> questions, choices, a_key;
	//all answers to all questions, ie {{this, that, the other}, {another, one more, and another}}
	vector<vector<string>> answers;
	//a random number vector, which randomize questions
	vector<int> q_nums;
	//randomize choices
	vector<vector<int>> a_nums;
	//hi_score_pos assigns position in the high score array
	//generic count variable to assist in building vectors with loops
	//display count is the question number displayed to user
	int hi_score_pos, count, display_count, user_score;
	float user_grade, user_tally;
	//flag to determine if new quiz has started
	bool initialize;
	//q_count is the number of questions to be asked
	int q_count = Q_MAX - SHORTEST;
	int user_difficulty = EASY;

	do
	{
		initialize = false;

		while (initialize == false)
		{
			switch (main_menu())
			{
			case(START):
				//initializing values, clearing vectors
				user_grade = 0.0;
				user_score = 0;
				display_count = 1;
				q_nums.clear();
				a_nums.clear();
				questions.clear();
				answers.clear();
				choices.clear();
				a_key.clear();
				user_tally = 0.0;
				count = 0;
				//building random number vector for question numbers
				q_nums = random_vect_generator(q_count);
				//building random number vect for the choices to be displayed per question
				while (count < q_count)
				{
					a_nums.push_back(random_vect_generator(A_MAX));
					count++;
				}
				//reset generic counter variable for future use
				count = 0;
				cout << endl;
				//set initialize flag to denote a started quiz
				initialize = true;
				//determine difficulty and its corresponding quiz doc
				switch (user_difficulty)
				{
				case(MED):
					quiz_doc = med_str;
					break;
				case(HARD):
					quiz_doc = hard_str;
					break;
				default:
					quiz_doc = easy_str;
				}
				//build quiz with selected doc
				quiz_builder(quiz_doc, choices, answers, questions);
				//main quiz loop
				for (int num : q_nums)
				{
					quiz_display(questions, answers, a_nums, num, display_count,
						user_score, user_difficulty, q_count, user_grade, user_tally);
				}
				//end quiz attempt and display results
				display_grade_score(user_score, user_grade);
				break;
			case(OPTIONS):
				//if user doesnt start the quiz, they can change quiz parameters
				options_menu(user_difficulty, q_count);
				break;
			}
		}
		
		high_scores_in.open("QUIZ_HI_SCORES.txt");

		for (int i = 0; i < SCORES_SIZE; i++)
		{
			//populate high score array from external high score doc
			high_scores_in >> hi_scores[i];
		}
		//determines the potential position in the high score array for user_score
		hi_score_pos = hi_score_compare(user_score, hi_scores);
		//if greater than -1, the user gained a high score
		if (hi_score_pos > -1)
		{
			high_scores_out.open("QUIZ_HI_SCORES.txt");
			cout << "\nNEW HIGH SCORE!\n";
			//place new high score in high score array 
			hi_scores[hi_score_pos] = user_score;
			for (int i = 0; i < SCORES_SIZE; i++)
			{
				//rewrite high_score doc to save scores for future use
				high_scores_out << hi_scores[i] << endl;
			}
			high_scores_out.close();
		}
		display_hi_scores(hi_scores);
		high_scores_in.close();
		//user can go again or end the program
	} while (again() != QUIT);

	easy_data.close();
	med_data.close();
	hard_data.close();
	return 0;
}