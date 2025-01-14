#pragma once
#include <M5Core2.h>
#include "logging.h"
#include <string_view>
/*
namespace Core2Client {
	class Timer {
	public:
		Timer() : m_start(getTime()) {}
		Timer(float start) : m_start(start) {}

		virtual ~Timer() = default;

		float get() const {
			float currentTimeMs = getTime();
			float elapsedTimeMs = currentTimeMs - m_start;
			return elapsedTimeMs;
		}

		void print() const {
			LOGLN("{:.2f}ms", get());
		}

		void print(std::string_view name) const {
			LOGLN("{} took {:.2f}ms", name, get());
		}

	private:
		float getTime() {return millis();}
		float m_start;
	};

}
*/