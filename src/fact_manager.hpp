//  RandomFactsQT
//  Copyright (C) 2025 provigz (Vankata453)
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/>.

#pragma once

#define FACTS_PER_REQUEST 20

#include <QList>

#include "fact.hpp"

class FactManager final
{
private:
  static FactManager* s_current;

public:
  static inline FactManager* current() { return s_current; }

public:
  FactManager();
  ~FactManager();

  const Fact& next_fact();

private:
  void read_last_facts();
  void save_last_facts();

  void request_new_facts();

private:
  QList<Fact> m_last_facts;
  QString m_last_facts_filename;

private:
  FactManager(const FactManager&) = delete;
  FactManager& operator=(const FactManager&) = delete;
};
