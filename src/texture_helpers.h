#pragma once

#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/ref.hpp>

#include <godot_cpp/variant/packed_byte_array.hpp>

godot::PackedByteArray image_to_stex(const godot::Ref<godot::Image> &p_image);
