/**
 * @file Observer.h
 *
 * @author SKL0067
 **/
#pragma once

class Subject;

class Observer {
public:
	virtual ~Observer() = default;

	virtual void notify(Subject* subject) = 0;
};
