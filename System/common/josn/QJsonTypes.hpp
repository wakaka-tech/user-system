#pragma once
#include "nlohmann/json.hpp"
#include <QString>
#include <QVariant>

inline void to_json(nlohmann::json & j, const QByteArray& byteArray) {
    j = byteArray.constData();
}
inline void from_json(const nlohmann::json & j, QByteArray & byteArray) {
    byteArray = QByteArray::fromStdString(j.get<std::string>());
}


inline void to_json(nlohmann::json & j, const QString & str) {
	j = str.toStdString();
}
inline void from_json(const nlohmann::json & j, QString & str) {
	str = QString::fromStdString(j.get<std::string>());
}

/** QVariant */
inline void to_json(nlohmann::json & j, const QVariant& v) {

    auto type = static_cast<QMetaType::Type>(v.type());
    if (type == QMetaType::QVariantList) {
        to_json(j, v.value<QVariantList>());
    }
    else if (type == QMetaType::QVariantMap) {
        to_json(j, v.value<QVariantMap>());
    }
    else if (type == QMetaType::QString) {
        j = v.toString().toStdString();
    }
    else if (type == QMetaType::Double) {
        j = v.toDouble();
    }
    else if (type == QMetaType::Bool) {
        j = v.toBool();
    }
    else if (type == QMetaType::Int) {
        j = v.toInt();
    }
    else if (type == QMetaType::UInt) {
        j = v.toUInt();
    }
    else if (type == QMetaType::LongLong) {
        j = v.toLongLong();
    }
    else if (type == QMetaType::ULongLong) {
        j = v.toULongLong();
    }
    else {
        j.clear();
    }
}

inline void from_json(const nlohmann::json & j, QVariant& v) {
    if (j.is_null()) {
        v = QVariant::fromValue(nullptr);
    }
    else if (j.is_number_unsigned()) {
        v = j.get<quint64>();
    }
    else if (j.is_number_integer()) {
        v = j.get<qint64>();
    }
    else if (j.is_number_float()) {
        v = j.get<qreal>();
    }
    else if (j.is_string()) {
        v = j.get<QString>();
    }
    else if (j.is_boolean()) {
        v = j.get<bool>();
    }
    else if (j.is_array()) {
        v = j.get<QVariantList>();
    }
    else {
        qDebug() << "unknown type!";
    }
}

/** QVariantMap */
inline void to_json(nlohmann::json & j, const QVariantMap & vmap) {
	for (auto it = vmap.cbegin(); it != vmap.cend(); ++it) {
        j[it.key().toStdString()] = it.value();
    }
}
inline void from_json(const nlohmann::json & j, QVariantMap & vmap) {
    for (auto it = j.cbegin(); it != j.cend(); ++it) {
        vmap[QString::fromStdString(it.key())] = it.value();
    }
}

