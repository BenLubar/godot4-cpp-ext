#pragma once

// IWYU pragma: private, include "dry.h"

#include <godot_cpp/core/class_db.hpp> // IWYU pragma: export

template <typename T>
struct requires_reference_property_getter {
	static constexpr bool value = !std::is_trivially_copy_constructible_v<T>;
};
template <typename T>
struct requires_reference_property_getter<godot::TypedArray<T>> {
	// TypedArray<T> is used for properties that don't get used from the gdextension side; otherwise, use PackedArray<T>
	static constexpr bool value = false;
};
template <typename T>
static constexpr bool requires_reference_property_getter_v = requires_reference_property_getter<T>::value;

godot::String enum_property_hint(const godot::String &type_name, bool is_bitfield);

#define DEFINE_PROPERTY_HELPER(m_name) \
{ \
		if (likely(_##m_name != new_##m_name)) { \
			_##m_name = new_##m_name; \
			emit_changed(); \
		} \
	}

#define DECLARE_PROPERTY(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	static_assert(!requires_reference_property_getter_v<m_type>); \
	[[nodiscard]] _ALWAYS_INLINE_ m_type get_##m_name() const { \
		return _##m_name; \
	} \
	void set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name)

#define DEFINE_PROPERTY(m_type, m_name, ...) \
	DECLARE_PROPERTY(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_NOIMP(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] m_type get_##m_name() const; \
	void set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name)

#define DECLARE_PROPERTY_IMPLGET(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] m_type get_##m_name() const override { \
		return _##m_name; \
	} \
	void set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name)

#define DECLARE_PROPERTY_IS(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	static_assert(!requires_reference_property_getter_v<m_type>); \
	[[nodiscard]] _ALWAYS_INLINE_ m_type is_##m_name() const { \
		return _##m_name; \
	} \
	void set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name)

#define DEFINE_PROPERTY_IS(m_type, m_name, ...) \
	DECLARE_PROPERTY_IS(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_IS_NOIMP(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] m_type is_##m_name() const; \
	void set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name)

#define DECLARE_PROPERTY_CR(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] _ALWAYS_INLINE_ m_type &get_##m_name##_ref() _LIFETIME_BOUND_ { \
		return _##m_name; /* caller must handle what the setter would have done */ \
	} \
	[[nodiscard]] _ALWAYS_INLINE_ const m_type &get_##m_name() const _LIFETIME_BOUND_ { \
		return _##m_name; \
	} \
	[[nodiscard]] m_type get_##m_name##_bind() const { \
		return get_##m_name(); \
	} \
	void set_##m_name(const m_type &new_##m_name)

#define DEFINE_PROPERTY_CR(m_type, m_name, ...) \
	DECLARE_PROPERTY_CR(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_CR_IS(m_type, m_name, ...) \
private: \
	m_type _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] _ALWAYS_INLINE_ m_type &is_##m_name##_ref() _LIFETIME_BOUND_ { \
		return _##m_name; /* caller must handle what the setter would have done */ \
	} \
	[[nodiscard]] _ALWAYS_INLINE_ const m_type &is_##m_name() const _LIFETIME_BOUND_ { \
		return _##m_name; \
	} \
	[[nodiscard]] m_type is_##m_name##_bind() const { \
		return is_##m_name(); \
	} \
	void set_##m_name(const m_type &new_##m_name)

#define DEFINE_PROPERTY_CR_IS(m_type, m_name, ...) \
	DECLARE_PROPERTY_CR_IS(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_REF(m_type, m_name, ...) \
	DECLARE_PROPERTY_CR(godot::Ref<m_type>, m_name __VA_OPT__(, ) __VA_ARGS__)

#define DEFINE_PROPERTY_REF(m_type, m_name, ...) \
	DECLARE_PROPERTY_REF(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_ARRAY(m_type, m_name, ...) \
	DECLARE_PROPERTY_CR(PackedArray<m_type>, m_name __VA_OPT__(, ) __VA_ARGS__)

#define DEFINE_PROPERTY_ARRAY(m_type, m_name, ...) \
	DECLARE_PROPERTY_ARRAY(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_REF_ARRAY(m_type, m_name, ...) \
	DECLARE_PROPERTY_ARRAY(godot::Ref<m_type>, m_name __VA_OPT__(, ) __VA_ARGS__)

#define DEFINE_PROPERTY_REF_ARRAY(m_type, m_name, ...) \
	DECLARE_PROPERTY_REF_ARRAY(m_type, m_name __VA_OPT__(, ) __VA_ARGS__) \
	DEFINE_PROPERTY_HELPER(m_name)

// can't use DECLARE_PROPERTY_CR because the type has a comma in it.
#define DECLARE_PROPERTY_DICTIONARY(m_key, m_value, m_name, ...) \
private: \
	godot::TypedDictionary<m_key, m_value> _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] _ALWAYS_INLINE_ godot::TypedDictionary<m_key, m_value> &get_##m_name##_ref() _LIFETIME_BOUND_ { \
		return _##m_name; /* caller must handle what the setter would have done */ \
	} \
	[[nodiscard]] _ALWAYS_INLINE_ const godot::TypedDictionary<m_key, m_value> &get_##m_name() const _LIFETIME_BOUND_ { \
		return _##m_name; \
	} \
	[[nodiscard]] godot::TypedDictionary<m_key, m_value> get_##m_name##_bind() const { \
		return get_##m_name(); \
	} \
	void set_##m_name(const godot::TypedDictionary<m_key, m_value> &new_##m_name)

#define DEFINE_PROPERTY_DICTIONARY(m_key, m_value, m_name, ...) \
	DECLARE_PROPERTY_DICTIONARY(m_key, m_value, m_name __VA_OPT__(, ) __VA_ARGS__)  \
	DEFINE_PROPERTY_HELPER(m_name)

#define DECLARE_PROPERTY_OBJECTID(m_type, m_name, ...) \
public: /* allow direct access to the ObjectID without going through ObjectDB twice */ \
	ObjectID _##m_name __VA_ARGS__; \
\
public: \
	[[nodiscard]] m_type *get_##m_name() const; \
	void set_##m_name(m_type *new_##m_name)

#ifdef SQUIRREL_ENABLED
#define DECLARE_PROPERTY_SCRIPT(m_name) \
	DECLARE_PROPERTY_REF(SquirrelScript, m_name); \
	DECLARE_PROPERTY_CR(String, m_name##_template); \
	Ref<SquirrelFunction> _##m_name##_import_cache
#endif

#define BIND_PROPERTY(m_type, m_name, ...) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(m_type, #m_name __VA_OPT__(, ) __VA_ARGS__), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_IS(m_type, m_name, ...) \
	ClassDB::bind_method(D_METHOD("is_" #m_name), &self_type::is_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(m_type, #m_name __VA_OPT__(, ) __VA_ARGS__), "set_" #m_name, "is_" #m_name)

#define BIND_PROPERTY_CR(m_type, m_name, ...) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(m_type, #m_name __VA_OPT__(, ) __VA_ARGS__), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_CR_IS(m_type, m_name, ...) \
	ClassDB::bind_method(D_METHOD("is_" #m_name), &self_type::is_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(m_type, #m_name __VA_OPT__(, ) __VA_ARGS__), "set_" #m_name, "is_" #m_name)

#define BIND_PROPERTY_NOT_SAVED(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(m_type, #m_name, PROPERTY_HINT_NONE, "", PROPERTY_USAGE_EDITOR), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_BITFIELD(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	static_assert(std::is_enum_v<m_type>); \
	ADD_PROPERTY(PropertyInfo(Variant::INT, #m_name, PROPERTY_HINT_FLAGS, enum_property_hint(enum_qualified_name_to_class_info_name(#m_type), true), PROPERTY_USAGE_DEFAULT | PROPERTY_USAGE_CLASS_IS_BITFIELD, enum_qualified_name_to_class_info_name(#m_type)), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_ENUM(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	static_assert(std::is_enum_v<m_type>); \
	ADD_PROPERTY(PropertyInfo(Variant::INT, #m_name, PROPERTY_HINT_ENUM, enum_property_hint(enum_qualified_name_to_class_info_name(#m_type), false), PROPERTY_USAGE_DEFAULT | PROPERTY_USAGE_CLASS_IS_ENUM, enum_qualified_name_to_class_info_name(#m_type)), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_RESOURCE(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, #m_name, PROPERTY_HINT_RESOURCE_TYPE, m_type::get_class_static()), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_NODE(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, #m_name, PROPERTY_HINT_NODE_TYPE, m_type::get_class_static()), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_RESOURCE_NOT_SAVED(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, #m_name, PROPERTY_HINT_RESOURCE_TYPE, m_type::get_class_static(), PROPERTY_USAGE_EDITOR), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_MULTILINE_TEXT(m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::STRING, #m_name, PROPERTY_HINT_MULTILINE_TEXT), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_VARIANT_ARRAY(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, #m_name, PROPERTY_HINT_TYPE_STRING, itos(m_type) + ":"), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_ENUM_ARRAY(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	static_assert(std::is_enum_v<m_type>); \
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, #m_name, PROPERTY_HINT_TYPE_STRING, itos(Variant::INT) + "/" + itos(PROPERTY_HINT_ENUM) + ":" + _mm_enum_property_hint(enum_qualified_name_to_class_info_name(#m_type), false)), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_RESOURCE_ARRAY(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, #m_name, PROPERTY_HINT_TYPE_STRING, itos(Variant::OBJECT) + "/" + itos(PROPERTY_HINT_RESOURCE_TYPE) + ":" + m_type::get_class_static()), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_RESOURCE_ARRAY_NOT_SAVED(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name##_bind); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, #m_name, PROPERTY_HINT_TYPE_STRING, itos(Variant::OBJECT) + "/" + itos(PROPERTY_HINT_RESOURCE_TYPE) + ":" + m_type::get_class_static(), PROPERTY_USAGE_EDITOR), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_OBJECTID_NOT_SAVED(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, #m_name, PROPERTY_HINT_RESOURCE_TYPE, m_type::get_class_static(), PROPERTY_USAGE_EDITOR), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_OBJECTID_NODE_NOT_SAVED(m_type, m_name) \
	ClassDB::bind_method(D_METHOD("get_" #m_name), &self_type::get_##m_name); \
	ClassDB::bind_method(D_METHOD("set_" #m_name, #m_name), &self_type::set_##m_name); \
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, #m_name, PROPERTY_HINT_NODE_TYPE, m_type::get_class_static(), PROPERTY_USAGE_EDITOR), "set_" #m_name, "get_" #m_name)

#define BIND_PROPERTY_DICTIONARY(m_key, m_value, m_name) \
	BIND_PROPERTY_CR(Variant::DICTIONARY, m_name, PROPERTY_HINT_DICTIONARY_TYPE, #m_key ";" #m_value)

#ifdef SQUIRREL_ENABLED
#define BIND_PROPERTY_SCRIPT(m_name) \
	BIND_PROPERTY_RESOURCE(SquirrelScript, m_name); \
	BIND_PROPERTY_CR(Variant::STRING, m_name##_template)
#endif

#define IMPLEMENT_PROPERTY_ONCHANGE(m_class, m_type, m_name, m_onchange) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		if (_##m_name != new_##m_name) { \
			_##m_name = new_##m_name; \
			m_onchange; \
		} \
	}
#define IMPLEMENT_PROPERTY_ONCHANGE_IS(m_class, m_type, m_name, m_onchange) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		if (_##m_name != new_##m_name) { \
			_##m_name = new_##m_name; \
			m_onchange; \
		} \
	}
#define IMPLEMENT_PROPERTY(m_class, m_type, m_name) \
	IMPLEMENT_PROPERTY_ONCHANGE(m_class, m_type, m_name, emit_changed())
#define IMPLEMENT_PROPERTY_IS(m_class, m_type, m_name) \
	IMPLEMENT_PROPERTY_ONCHANGE_IS(m_class, m_type, m_name, emit_changed())
#define IMPLEMENT_PROPERTY_SIMPLE(m_class, m_type, m_name) \
	IMPLEMENT_PROPERTY_ONCHANGE(m_class, m_type, m_name, )
#define IMPLEMENT_PROPERTY_SIMPLE_IS(m_class, m_type, m_name) \
	IMPLEMENT_PROPERTY_ONCHANGE_IS(m_class, m_type, m_name, )
#define IMPLEMENT_PROPERTY_OBJECTID_ONCHANGE(m_class, m_type, m_name, m_onchange) \
	m_type *m_class::get_##m_name() const { \
		return Object::cast_to<m_type>(ObjectDB::get_instance(_##m_name)); \
	} \
	void m_class::set_##m_name(m_type *new_##m_name) { /* NOLINT(bugprone-macro-parentheses) */ \
		_##m_name = new_##m_name ? new_##m_name->get_instance_id() : ObjectID(); \
		m_onchange; /* always calls onchange for now; decide whether this needs to check the old value eventually */ \
	}
#define IMPLEMENT_PROPERTY_OBJECTID_SIMPLE(m_class, m_type, m_name) \
	IMPLEMENT_PROPERTY_OBJECTID_ONCHANGE(m_class, m_type, m_name, )
#define IMPLEMENT_PROPERTY_ONSET(m_class, m_type, m_name, m_onset) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		_##m_name = new_##m_name; \
		m_onset; \
	}
#define IMPLEMENT_PROPERTY_ONCHANGE_SIGNAL(m_class, m_type, m_name, m_onchange) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		if (_##m_name != new_##m_name) { \
			if (_##m_name.is_valid()) { \
				_##m_name->disconnect(CHANGED, callable_mp(this, &m_class::m_onchange)); \
			} \
			_##m_name = new_##m_name; \
			if (_##m_name.is_valid()) { \
				_##m_name->connect(CHANGED, callable_mp(this, &m_class::m_onchange)); \
			} \
			m_onchange(); \
		} \
	}
#define IMPLEMENT_PROPERTY_ONCHANGE_SIGNAL_DEFERRED(m_class, m_type, m_name, m_onchange) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		if (_##m_name != new_##m_name) { \
			if (_##m_name.is_valid()) { \
				_##m_name->disconnect(CHANGED, callable_mp(this, &m_class::m_onchange)); \
			} \
			_##m_name = new_##m_name; \
			if (_##m_name.is_valid()) { \
				_##m_name->connect(CHANGED, callable_mp(this, &m_class::m_onchange), CONNECT_DEFERRED); \
			} \
			m_onchange(); \
		} \
	}
#define IMPLEMENT_PROPERTY_SIGNAL(m_class, m_type, m_name, m_signal, m_callback) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		if (_##m_name != new_##m_name) { \
			if (_##m_name.is_valid()) { \
				_##m_name->disconnect(m_signal, callable_mp(this, m_callback)); \
			} \
			_##m_name = new_##m_name; \
			if (_##m_name.is_valid()) { \
				_##m_name->connect(m_signal, callable_mp(this, m_callback)); \
			} \
		} \
	}
#define IMPLEMENT_PROPERTY_ARRAY_CHANGED(m_class, m_type, m_name, m_callback) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		for (int64_t i = 0; i < _##m_name.size(); i++) { \
			Object *item = _##m_name[i].ptr(); \
			if (item) { \
				item->disconnect(CHANGED, callable_mp(this, m_callback)); \
			} \
		} \
		_##m_name = new_##m_name; \
		for (int64_t i = 0; i < _##m_name.size(); i++) { \
			Object *item = _##m_name[i].ptr(); \
			if (item) { \
				item->connect(CHANGED, callable_mp(this, m_callback)); \
			} \
		} \
		callable_mp(this, m_callback).call(); \
	}
#define IMPLEMENT_PROPERTY_ARRAY_CHANGED_ITEM(m_class, m_type, m_name, m_callback) \
	void m_class::set_##m_name(std::conditional_t<std::is_trivially_copy_constructible_v<m_type>, m_type, const m_type &> new_##m_name) { \
		for (int64_t i = 0; i < _##m_name.size(); i++) { \
			Object *item = _##m_name[i]; \
			if (item) { \
				item->disconnect(CHANGED, callable_mp(this, m_callback).bind(item)); \
			} \
		} \
		_##m_name = new_##m_name; \
		for (int64_t i = 0; i < _##m_name.size(); i++) { \
			Object *item = _##m_name[i]; \
			if (item) { \
				item->connect(CHANGED, callable_mp(this, m_callback).bind(item)); \
				callable_mp(this, m_callback).call(item); \
			} \
		} \
	}
#define IMPLEMENT_PROPERTY_DICTIONARY_ONCHANGE(m_class, m_key, m_value, m_name, m_onchange) \
	void m_class::set_##m_name(const TypedDictionary<m_key, m_value> &new_##m_name) { \
		if (_##m_name != new_##m_name) { \
			_##m_name = new_##m_name; \
			m_onchange; \
		} \
	}
#define IMPLEMENT_PROPERTY_DICTIONARY(m_class, m_key, m_value, m_name) \
	IMPLEMENT_PROPERTY_DICTIONARY_ONCHANGE(m_class, m_key, m_value, m_name, emit_changed())
#define IMPLEMENT_PROPERTY_DICTIONARY_SIMPLE(m_class, m_key, m_value, m_name) \
	IMPLEMENT_PROPERTY_DICTIONARY_ONCHANGE(m_class, m_key, m_value, m_name, )

#ifdef SQUIRREL_ENABLED
#define IMPLEMENT_PROPERTY_SCRIPT(m_class, m_name) \
	IMPLEMENT_PROPERTY(m_class, Ref<SquirrelScript>, m_name); \
	IMPLEMENT_PROPERTY(m_class, String, m_name##_template)
#endif
