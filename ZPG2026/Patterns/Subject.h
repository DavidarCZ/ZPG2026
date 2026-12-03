/**
 * @file Subject.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Observer.h"
#include <vector>

class Subject {
private:
	std::vector<Observer*> observers;

public:
	virtual ~Subject() = default;

	void attach(Observer* observer) {
		this->observers.push_back(observer);
	}
	void detach(Observer* observer) {
		for (size_t i = 0; i < this->observers.size(); i++) {
			if (this->observers[i] == observer) {
				this->observers.erase(this->observers.begin() + i);
				return;
			}
		}
	}
	void notifyAll() {
		for (Observer* observer : observers) {
			observer->notify(this);
		}
	}
};
