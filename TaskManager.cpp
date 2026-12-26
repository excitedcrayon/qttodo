#include "TaskManager.h"
#include <vector>

bool TaskManager::checkUserInput(const Task& task) const {
    return !task.name.empty() && !task.description.empty();
}

bool TaskManager::checkTaskId(int id) const {
    return id >= 0 && id < static_cast<int>(taskList.size());
}

void TaskManager::addTaskToList(const std::string& name, const std::string& description){
    Task newTask{nextId, name, description, "No"};
    if ( TaskManager::checkUserInput(newTask) ) {
        taskList.push_back(newTask);
        nextId++;
    }
}

void TaskManager::updateTaskInList(int id, const std::string& complete){
    if ( TaskManager::checkTaskId(id) ) {
        taskList.at(id).complete = complete;
    }
}

void TaskManager::deleteTaskInList(int id){
    if ( TaskManager::checkTaskId(id) ) {
        taskList.erase(taskList.begin() + id);
    }
}

const std::vector<Task>& TaskManager::getTasks() const{
    return taskList;
}