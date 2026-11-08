/**
 * @file Observable.h
 *
 * @author SKL0067
 **/
#pragma once

#include "Observer.h"
#include <vector>
#include <algorithm>

class Observable {
private:
	std::vector<Observer*> observers;

public:
	virtual ~Observable() = default;

	void registerObserver(Observer* observer) {
		this->observers.push_back(observer);
	}
	void removeObserver(Observer* observer) {
		this->observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
	}
	void notify() {
		for (Observer* observer : observers) {
			observer->update(this);
		}
	}
};
