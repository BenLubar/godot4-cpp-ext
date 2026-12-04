#include "dry.h"

PackedByteArray image_to_stex(const Ref<Image> &p_image) {
	ERR_FAIL_COND_V(p_image.is_null() || p_image->is_empty(), {});

	PackedInt32Array header;

	const int32_t num_mips = p_image->get_mipmap_count();
	header.resize(13 + (2 * num_mips));

	int64_t i = 0;
	header[i++] = 'G' | ('S' << 8) | ('T' << 16) | ('F' << 24);
	header[i++] = 1; // format version
	header[i++] = p_image->get_width();
	header[i++] = p_image->get_width();
	header[i++] = p_image->get_data_size();
	header[i++] = static_cast<int32_t>(p_image->get_format());
	header[i++] = num_mips;

	int32_t prev_offset = 0;
	for (int32_t j = 0; j <= num_mips; j++) {
		const int32_t offset = p_image->get_mipmap_offset(j);
		if (j != 0) {
			header[i++] = offset - prev_offset;
		}
		prev_offset = offset;
		header[i++] = offset;
	}

	header[i++] = p_image->get_mipmap_offset(num_mips + 1) - prev_offset;

	header[i++] = 0; // detection flags
	header[i++] = 0; // streaming min
	header[i++] = 0; // streaming max
	header[i++] = 0; // reserved

	DEV_ASSERT(i == header.size());

	return header.to_byte_array() + p_image->get_data();
}
