/**
 * @file Observable.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Observer.h"
#include <vector>

class Observable {
private:
	std::vector<Observer*> observers;

public:
	virtual ~Observable() = default;

	void registerObserver(Observer* observer) {
		this->observers.push_back(observer);
	}
	void removeObserver(Observer* observer) {
		for (size_t i = 0; i < this->observers.size(); i++) {
			if (this->observers[i] == observer) {
				this->observers.erase(this->observers.begin() + i);
				return;
			}
		}
	}
	void notify() {
		for (Observer* observer : observers) {
			observer->update(this);
		}
	}
};
