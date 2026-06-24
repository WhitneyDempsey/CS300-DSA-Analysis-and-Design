/*
 * ABCUCoursePlanner.cpp
 *
 *  Created on: Jun 19, 2026
 *      Author: Whitney
 */
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// Stores information about a course
struct Course {

	string courseNumber;
	string courseTitle;
	vector<string> prerequisites;
};

// Node used by the Binary Search Tree
struct Node {

	Course course;
	Node* left;
	Node* right;

	Node(Course aCourse) {
		course = aCourse;
		left = nullptr;
		right = nullptr;
	}
};

// Binary Search Tree class
class BinarySearchTree {

private:
	Node* root;

public:

	// Constructor
	BinarySearchTree() {
		root = nullptr;
	}

	void Insert(Course course) {
		root = insertCourse(root, course);
	}

	Course Search(string courseNumber) {
		return searchCourse(root, courseNumber);
	}

	void PrintCourseList() {
		inOrder(root);
	}

	bool IsEmpty() {
		return root == nullptr;
	}

private:

	Node* insertCourse(Node* node, Course course) {

		if (node == nullptr) {
			return new Node(course);
		}

		if (course.courseNumber < node->course.courseNumber) {
			node->left = insertCourse(node->left, course);
		}

		else if (course.courseNumber > node->course.courseNumber) {
			node->right = insertCourse(node->right, course);
		}

		return node;
	}

	Course searchCourse(Node* node, string courseNumber) {

		if (node == nullptr) {
			return Course();
		}

		if (courseNumber == node->course.courseNumber) {
			return node->course;
		}

		if (courseNumber < node->course.courseNumber) {
			return searchCourse(node->left, courseNumber);
		}

		return searchCourse(node->right, courseNumber);
	}

	void inOrder(Node* node) {
		if (node != nullptr) {

			inOrder(node->left);

			cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;

			inOrder(node->right);
		}
	}
};

void loadCourses(string fileName, BinarySearchTree& tree) {

	ifstream file(fileName);

	if (!file.is_open()) {
		cout << "Error: Unable to open file." << endl;
		return;
	}

	string line;

	while (getline(file, line)) {

		stringstream ss(line);
		string token;

		vector<string> tokens;

		while (getline(ss, token, ',')) {
			tokens.push_back(token);
		}

		if (tokens.size() < 2) {
			continue;
		}

		Course course;

		course.courseNumber = tokens[0];
		course.courseTitle = tokens[1];

		for (unsigned int i = 2; i < tokens.size(); i++) {

			if (!tokens[i].empty()) {
				course.prerequisites.push_back(tokens[i]);
			}
		}

		tree.Insert(course);
	}

	file.close();
}

int main() {

    BinarySearchTree tree;

    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

    	cout << endl;
    	cout << " 1. Load Data Structure." << endl;
    	cout << " 2. Print Course List." << endl;
    	cout << " 3. Print Course." << endl;
    	cout << " 9. Exit." << endl;
    	cout << endl;

    	cout << "What would you like to do? ";
    	cin >> choice;

    	if (choice == 1) {

    		loadCourses("CS 300 ABCU_Advising_Program_Input.csv", tree);

    		cout << "Data loaded successfully." << endl;
    	}

    	else if (choice == 2) {

    		if (tree.IsEmpty()) {
    			cout << "Please load the course data first." << endl;
    		}

    		else {

    			cout << endl;
    			cout << "Here is a sample schedule:" << endl;
    			cout << endl;

    			tree.PrintCourseList();
    		}
    	}

    	else if (choice == 3) {

    		if (tree.IsEmpty()) {
    			cout << "Please load the course data first." << endl;
    		}

    		else {
    			string courseNumber;

    			cout << "What course do you want to know about? ";
    			cin >> courseNumber;

    			transform(courseNumber.begin(), courseNumber.end(), courseNumber.begin(), ::toupper);

    			Course course = tree.Search(courseNumber);

    			if (course.courseNumber.empty()) {
    				cout << "Course not found." << endl;
    			}
    			else {
    				cout << course.courseNumber << ", " << course.courseTitle << endl;

    				cout << "Prerequisites: ";

    				if (course.prerequisites.empty()) {
    					cout << "None";
    				}
    				else {

    					for (unsigned int i = 0; i < course.prerequisites.size(); i++) {
    						cout << course.prerequisites[i];

    						if (i < course.prerequisites.size() - 1) {
    							cout << ", ";
    						}
    					}
    				}

    				cout << endl;
    			}
    		}
    	}

    	else if (choice == 9) {
    		cout << "Thank you for using the course planner!" << endl;
    	}

    	else {
    		cout << choice << " is not a valid option." << endl;
    	}
    }

    return 0;
}
