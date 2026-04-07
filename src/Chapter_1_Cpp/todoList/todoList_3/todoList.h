#pragma once
#ifndef TODOLIST_H
#define TODOLIST_H

#include <vector>
#include <string>
#include <fstream>


class todoList
{
public:
	// 构造函数
	todoList();
	explicit todoList(const std::string& file);

	// 任务处理
	void addTask(const std::string& task);
	void viewTasks()const;
	void deleteTasks(int taskNumber);
	void clearAllTasks();

	// 文件处理
	bool saveToFile()const;
	bool loadFromFile();
	bool saveToFile(const std::string& customFilename)const;
	bool loadFromFile(const std::string& customFilename);

	// 辅助方法
	bool taskIsEmpty()const;
	int getTaskCount()const;
	std::string getTaskbyIndex(int index)const;

	std::string getFilename()const;
	void setFilename(std::string& newCustomFilename);
	void displayStatic()const;

private:
	std::vector<std::string> tasks;
	std::string filename;

	void displayTaskInternal()const;
	bool indexIsValid(int number)const;
};

#endif // !TODOLIST_H

