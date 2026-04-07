#include "todoList.h"

#include <iostream>
#include <limits>
#include <algorithm>

todoList::todoList() :filename("todoList.txt") {
	loadFromFile();
}

todoList::todoList(const std::string& file) :filename(file) {
	loadFromFile();
}

bool todoList::taskIsEmpty()const {
	return tasks.empty();
}

bool todoList::indexIsValid(int number)const {
	return(number >= 1 && number <= static_cast<int>(tasks.size()));
}

void todoList::displayTaskInternal()const {
	for (int i = 0; i < tasks.size(); i++) {
		std::cout << i + 1 << ". " << tasks[i] << std::endl;
	}
}

void todoList::addTask(const std::string& task) {
	tasks.push_back(task);
}

void todoList::deleteTasks(int taskNumber) {
	if (taskIsEmpty()) {
		std::cout << "当前没有可删除任务" << std::endl;
		return;
	}

	if (taskNumber >= 1 && taskNumber <= tasks.size()) {
		std::string deletedTask = tasks[taskNumber - 1];
		tasks.erase(tasks.begin() + taskNumber - 1);
		std::cout << deletedTask << "已成功删除" << std::endl;
		return;
	}
	else {
		std::cout << "当前输入任务选项不存在，请重试" << std::endl;
	}
}

void todoList::viewTasks()const {
	if (taskIsEmpty()) {
		std::cout << "您还未添加任务，可以添加您要完成的任务" << std::endl;
		return;
	}
	std::cout << "<-----您有以下待完成的任务----->" << std::endl;
	displayTaskInternal();
	std::cout << "您当前有" << tasks.size() << "个任务待完成" << std::endl;
}

void todoList::clearAllTasks() {
	tasks.clear();
	std::cout << "所有任务已清空" << std::endl;
}

bool todoList::saveToFile()const {
	saveToFile(filename);
	return true;
}

bool todoList::saveToFile(const std::string& customFilename)const {
	std::ofstream outputFile(customFilename);

	if (!outputFile.is_open()) {
		std::cout << "文件打开失败" << std::endl;
		return false;
	}

	for (int i = 0; i < tasks.size(); i++) {
		outputFile << tasks[i] << std::endl;
	}

	outputFile.close();
	std::cout << tasks.size() << "个任务已成功保存至文件" << std::endl;
	return true;
}

bool todoList::loadFromFile() {
	loadFromFile(filename);
	return true;
}

bool todoList::loadFromFile(const std::string& customFilename) {
	std::ifstream inFile(customFilename);

	if (!inFile.is_open()) {
		std::cout << "文件打开失败" << std::endl;
		return false;
	}

	std::vector<std::string> loadedTask;
	int loadCount = 0;
	std::string task;

	while (std::getline(inFile, task)) {
		loadedTask.push_back(task);
		loadCount++;
	}

	inFile.close();

	if (loadCount > 0) {
		tasks = loadedTask;
		filename = customFilename;
		std::cout << "已加载了" << loadCount << "个任务" << std::endl;
		return true;
	}

	return false;
}

int todoList::getTaskCount()const {
	return static_cast<int>(tasks.size());
}

std::string todoList::getTaskbyIndex(int index)const {
	if (!indexIsValid(index)) {
		return "输入索引错误";
	}

	return tasks[index - 1];
}

std::string todoList::getFilename()const {
	return filename;
}

void todoList::setFilename(std::string& newCustomFilename) {
	filename = newCustomFilename;
	std::cout << "文件名已更改为" << filename << std::endl;
}

void todoList::displayStatic()const {
	std::cout << "<-----任务统计信息如下----->" << std::endl;
	std::cout << "任务总数：" << getTaskCount() << std::endl;
	std::cout << "存储文件：" << getFilename() << std::endl;
	std::cout << "是否为空？" << (taskIsEmpty() ? "是" : "否") << std::endl;

	if (!taskIsEmpty()) {
		std::cout << "前三个待做任务是：" << std::endl;
		for (int i = 0; i < std::min(3, getTaskCount()); i++) {
			std::cout << i + 1 << ". " << tasks[i] << std::endl;
		}
	}
}