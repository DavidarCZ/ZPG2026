/**
 * @file Observer.h
 *
 * @author SKL0067
 **/
#pragma once

class Observable;

class Observer {
public:
	virtual ~Observer() = default;

	virtual void update(Observable* observable) = 0;
};
