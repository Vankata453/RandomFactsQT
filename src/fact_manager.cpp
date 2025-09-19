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

#include "fact_manager.hpp"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtDebug>

FactManager* FactManager::s_current = nullptr;

FactManager::FactManager() :
  m_last_facts(),
  m_last_facts_filename()
{
  m_last_facts.reserve(FACTS_PER_REQUEST);
  read_last_facts();

  s_current = this;
}

FactManager::~FactManager()
{
  save_last_facts();
  s_current = nullptr;
}

const Fact&
FactManager::next_fact()
{
  for (Fact& fact : m_last_facts)
  {
    if (!fact.shown)
    {
      fact.shown = true;
      return fact;
    }
  }

  request_new_facts();
  assert(!m_last_facts.empty());

  Fact& fact = m_last_facts[0];
  fact.shown = true;
  return fact;
}

void
FactManager::read_last_facts()
{
  QDir dir("data/facts");

  dir.setNameFilters({ "*.json" });

  const QFileInfoList file_list = dir.entryInfoList(QDir::Files, QDir::Name);
  if (file_list.isEmpty())
  {
    qWarning() << "No JSON fact files found!";
    return;
  }
  m_last_facts_filename = file_list.last().filePath();
  qDebug() << "Last JSON fact file:" << m_last_facts_filename;

  QFile file(m_last_facts_filename);
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
  {
    qWarning() << "Couldn't open last JSON fact file '" << m_last_facts_filename << "':" << m_last_facts_filename;
    return;
  }
  const QByteArray file_data = file.readAll();
  file.close();

  QJsonParseError json_error;
  QJsonDocument doc = QJsonDocument::fromJson(file_data, &json_error);
  if (doc.isNull())
  {
    qWarning() << "Failed to parse last JSON fact file '" << m_last_facts_filename << "':" << json_error.errorString();
    return;
  }
  if (!doc.isObject())
  {
    qWarning() << "Failed to parse last JSON fact file '" << m_last_facts_filename << "': Root is not a valid JSON object!";
    return;
  }

  QJsonObject obj = doc.object();
  if (!obj.contains("facts") || !obj["facts"].isArray())
  {
    qWarning() << "Failed to parse last JSON fact file '" << m_last_facts_filename << "': No valid 'facts' array found!";
    return;
  }

  QJsonArray facts = obj["facts"].toArray();
  for (const auto& fact : facts)
  {
    if (!fact.isObject())
    {
      qWarning() << "Invalid fact in last JSON fact file '" << m_last_facts_filename << "': Not a valid JSON object!";
      continue;
    }

    QJsonObject fact_json = fact.toObject();
    if (!fact_json.contains("category") || !fact_json["category"].isString() ||
        !fact_json.contains("content") || !fact_json["content"].isString())
    {
      qWarning() << "Invalid fact object in last JSON fact file '" << m_last_facts_filename << "': No 'category' or 'content' specified!";
      continue;
    }

    Fact fact_obj;
    fact_obj.category = fact_json["category"].toString();
    fact_obj.content = fact_json["content"].toString();
    fact_obj.shown = (fact_json.contains("shown") && fact_json["shown"].isBool() ? fact_json["shown"].toBool() : false);
    m_last_facts << std::move(fact_obj);
  }
}

void
FactManager::save_last_facts()
{
  if (m_last_facts_filename.isEmpty())
    return;

  QJsonArray facts;
  for (const Fact& fact : m_last_facts)
  {
    QJsonObject fact_json;
    fact_json["category"] = fact.category;
    fact_json["content"] = fact.content;
    fact_json["shown"] = fact.shown;
    facts << fact_json;
  }

  QJsonObject root;
  root["facts"] = facts;

  QJsonDocument doc(root);

  QFile file(m_last_facts_filename);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
  {
    qWarning() << "Couldn't open last JSON fact file '" << m_last_facts_filename << "' for writing!";
    return;
  }

  file.write(doc.toJson(QJsonDocument::Indented));
  qDebug() << "Saved last JSON fact file:" << m_last_facts_filename;
}

void
FactManager::request_new_facts()
{
  // TODO
}
