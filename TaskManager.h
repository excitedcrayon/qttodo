#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#pragma once
#include <iostream>
#include <vector>

struct Task {
    int id;
    std::string name;
    std::string description;
    std::string complete;
};

class TaskManager {
    private:
        std::vector<Task> taskList;
        int nextId = 0;

    public:
        bool checkUserInput(const Task& task) const;
        bool checkTaskId(int id) const;
        void addTaskToList(const std::string& name, const std::string& description);
        void updateTaskInList(int id, const std::string& complete);
        void deleteTaskInList(int id);
        const std::vector<Task>& getTasks() const;
};

#endif // TASKMANAGER_H