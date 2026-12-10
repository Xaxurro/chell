// CString.h
// This header is a general purpose util header to use strings without allocating memory on the heap
// Official Repo: https://github.com/Xaxurro/cstring
// check it out to report bugs, or to see examples under `tests/`
//
// HOW TO USE THIS:
// Only copy this file and use the non `_unchecked` functions,
// those are meant only to be used internally and legibility

#define CSTRING_VERSION "v0.2"

#pragma once
#include <string.h>

// Stands for "VString Format", used in printf to print a `vstring`, example: printf(VSF, (int)vstring->size, vstring->data)
#define VSF				"%.*s"
#define VSTRING_EMPTY			(vstring) { .data = "", .size = 0 }
#define BSTRING_EMPTY			(bstring) { .data = "", .size = 0 }
#define CSTRING_EXIT_FAILURE		1
#define CSTRING_EXIT_SUCCESS		0
#define CSTRING_ERROR_ARRAY_FULL	((size_t) - 6)
#define CSTRING_ERROR_ARRAY_NULL	((size_t) - 5)
#define CSTRING_ERROR_OUT_OF_SPACE	((size_t) - 4)
#define CSTRING_ERROR_OUT_OF_BOUNDS	((size_t) - 3)
#define CSTRING_ERROR_EMPTY		((size_t) - 2)
#define CSTRING_ERROR_NOT_FOUND		((size_t) - 1)

//@struct vstring
//@desc string in memory self aware of it's size through `size`, should only be modifiable through `vstring_*` functions
typedef struct {
	const char* data;
	size_t size;
} vstring;

//@const BSTRING_SIZE 
//@desc Max size of a `bstring`
#define CSTRING_BSTRING_SIZE 256

//@struct bstring
//@desc helper struct to manipulate string data
typedef struct {
	char data[CSTRING_BSTRING_SIZE];
	size_t size;
} bstring;

//@func cstring_is_empty
//@return true if `cstr` is an empty `cstring`
//@return false otherwise
static inline bool cstring_is_empty(const char* cstr, const size_t cstr_size) {
	return cstr == NULL || cstr[0] == '\0' || cstr_size == 0;
}

//@func vstring_is_empty
//@return true if `str` is an empty `vstring`
//@return false otherwise
static inline bool vstring_is_empty(const vstring* str) {
	return str == NULL || str->size == 0;
}

//@function vstring_from
//@type HELPER
//@desc takes `cstring` and transforms it into a `vstring`
static inline vstring vstring_from(const char* str) {
	if (str == NULL) return VSTRING_EMPTY;
	return (vstring) {
		.data = str,
		.size = strlen(str),
	};
}

//@function vstring_compare
//@type HELPER
//@desc compares `a` and `b` to see which is larger
//@return 0 both are completly equal
//@return 1 `a` is larger
//@return 2 `b` is larger
static inline size_t vstring_compare(const vstring* a, const vstring* b);

//@function vstring_equals
//@type HELPER
//@desc compares if `str` and `cstr` are exactly equal
static inline bool vstring_equals(const vstring* str, const char* cstr, const size_t cstr_size);

//@function vstring_get_char
//@type HELPER
//@return character in `str` at position `i`
static inline char vstring_get_char(const vstring* str, const size_t i);

//@function vstring_count
//@type HELPER
//@return count of `search` within `str`
//@return 0 if search.size > str.size
static inline size_t vstring_count(const vstring* str, const vstring* search);

//@func vstring_to_cstr
//@description puts the contents of `str` onto `cstr`
static inline size_t vstring_to_cstr(vstring* str, char* cstr, size_t cstr_size);

//@func vstring_remove_left
//@description removes `size` characters from the left of `str`, if can't trim it does nothing
static inline void vstring_remove_left(vstring* str, size_t size);

//@func vstring_remove_right
//@description removes `size` characters from the right of `str`, if can't trim it does nothing
static inline void vstring_remove_right(vstring* str, size_t size);

//@func vstring_duplicate
//@description creates a copy of `str` in the same address
static inline vstring vstring_duplicate(const vstring* str);

//@func vstring_copy_left
//@description Creates a new `vstring` on the same address with a new independent size
static inline vstring vstring_copy_left(const vstring* str, size_t size);

//@func vstring_copy_right
//@description Creates a new `vstring` on the same address with a new independent size the begins at the right of `str`
static inline vstring vstring_copy_right(const vstring* str, size_t size);

//@func vstring_copy_after
//@description Creates a new `vstring` on the same address with a new independent size the begins at `start` and with `size` size
//@return `VSTRING_EMPTY` `str->size` or `size` == 0, also if `start` == `str->size`
static inline vstring vstring_copy_after(const vstring* str, size_t start, size_t size);

//@func vstring_has_prefix
//@desc checks if `str` starts with `prefix`, doesn't considers \0 a character and NULL as ""
//@return `true` if match
//@return `false` if mismatch
static inline bool vstring_has_prefix(const vstring* str, const vstring* prefix);

//@func vstring_has_suffix
//@desc checks if `str` ends with `suffix`, doesn't considers \0 a character and NULL as ""
//@return `true` if match
//@return `false` if mismatch
static inline bool vstring_has_suffix(const vstring* str, const vstring* suffix);

//@func vstring_find_first
//@return position of the first ocurrence of `search` inside of `str`
//@return `CSTRING_ERROR_NOT_FOUND` if can't find it
static inline size_t vstring_find_first(const vstring* str, const vstring* search);

//@func vstring_find_first_after
//@return position of the first ocurrence of `search` inside of `str` after `after` characters (Inclusive)
//@return `CSTRING_ERROR_NOT_FOUND` if can't find it
static inline size_t vstring_find_first_after(const vstring* str, const vstring* search, size_t after);

//@func vstring_split
//@desc Stores splitted chunks of `str` on `output`
//@arg delimeter: Delimeter to split `str`
//@arg output: Array where the splitted strings are stored
//@arg output_items: Size of `output`
//@return exit code
//@return 1 if delimeter.size > str.size
static inline size_t vstring_split(const vstring* str, const vstring* delimeter, vstring output[], size_t output_items);


//@func bstring_is_empty
//@return true if `str` is an empty `bstring`
//@return false otherwise
static inline bool bstring_is_empty(const bstring* builder) {
	return builder == NULL || builder->size == 0;
}

//@func bstring_is_full
//@return if `size` *would* overflow the `CSTRING_BSTRING_SIZE` constant
static inline bool bstring_is_full(const size_t size) {
	return size >= CSTRING_BSTRING_SIZE;
}

//@func bstring_from
//@desc preffered method to init `bstring`
//@return new `bstring` struct
static inline bstring bstring_from(const char* str);

//@func bstring_duplicate
//@description creates a copy of `str` with `str.size` characters 
static inline bstring bstring_duplicate(bstring* builder);

//@func bstring_concat
//@desc copies `str` data into `builder`
//@return exit code
static inline size_t bstring_concat(bstring* builder, const vstring* str);

//@func bstring_join
//@param str: array of `vstring`s
//@param str_count: array `str` count
//@param separator: `vstring` to put in the middle of `str` value
//@desc copies `str` data into `builder`
//@return error code `CSTRING_ERROR_NOT_ENOUGH_SPACE`
static inline size_t bstring_join(bstring* builder, const vstring str[], const size_t str_count, const vstring* separator);

static inline size_t vstring_compare_unchecked(const vstring* a, const vstring* b) {
	if (a->size != b->size)
		return a->size > b->size ? 1 : 2;
	for (size_t i = 0; i < a->size; i++)
		if (a->data[i] != b->data[i])
			return a->data[i] > b->data[i] ? 1 : 2;
	return 0;
}
static inline size_t vstring_compare(const vstring* a, const vstring* b) {
	if (vstring_is_empty(a) && vstring_is_empty(b)) return 0;
	if (vstring_is_empty(b)) return 1;
	if (vstring_is_empty(a)) return 2;
	return vstring_compare_unchecked(a, b);
}

static inline bool vstring_equals_unchecked(const vstring* str, const char* cstr) {
	if (str->size != strlen(cstr)) return false;
	for (size_t i = 0; i < str->size; i++)
		if (cstr[i] != str->data[i]) return false;
	return true;
}
static inline bool vstring_equals(const vstring* str, const char* cstr, const size_t cstr_size) {
	if (vstring_is_empty(str) && cstring_is_empty(cstr, cstr_size)) return true;
	if (vstring_is_empty(str) || cstring_is_empty(cstr, cstr_size)) return false;
	return vstring_equals_unchecked(str, cstr);
}

static inline char vstring_get_char_unchecked(const vstring* str, const size_t i) {
	return str->data[i];
}
static inline char vstring_get_char(const vstring* str, const size_t i) {
	if (vstring_is_empty(str)) return '\0';
	if (i >= str->size) return '\0';
	return vstring_get_char_unchecked(str, i);
}

static inline size_t vstring_count_unchecked(const vstring* str, const vstring* search) {
	size_t count = 0;
	for (size_t i = 0; i < str->size; i++) {
		if (vstring_get_char_unchecked(str, i) == vstring_get_char_unchecked(search, 0)) {
			bool found = true;
			if (search->size > 1) for (size_t j = 1; j < search->size; j++)
				if (vstring_get_char_unchecked(str, i+j) != vstring_get_char_unchecked(search, j))
					found = false;
			if (found) count++;
		}
	}
	return count;
}
static inline size_t vstring_count(const vstring* str, const vstring* search) {
	if (vstring_is_empty(str)) return 0;
	if (vstring_is_empty(search)) return 0;
	if (vstring_compare_unchecked(str, search) == 2) return 0;
	return vstring_count_unchecked(str, search);
}

static inline void vstring_to_cstr_unchecked(vstring* str, char* cstr) {
	for (size_t i = 0; i < str->size; i++) {
		cstr[i] = vstring_get_char_unchecked(str, i);
	}
	cstr[str->size] = '\0';
}
static inline size_t vstring_to_cstr(vstring* str, char* cstr, size_t cstr_size) {
	if (vstring_is_empty(str)) return CSTRING_ERROR_EMPTY;
	if (cstr_size == 0) return CSTRING_ERROR_EMPTY;
	if (str->size >= cstr_size) return CSTRING_ERROR_ARRAY_FULL;
	vstring_to_cstr_unchecked(str, cstr);
	return CSTRING_EXIT_SUCCESS;
}

static inline void vstring_remove_left_unchecked(vstring* str, size_t size) {
	str->size -= size;
	str->data += size;
}
static inline void vstring_remove_left(vstring* str, size_t size) {
	if (vstring_is_empty(str)) return;
	if (size > str->size) size = str->size;
	vstring_remove_left_unchecked(str, size);
}

static inline void vstring_remove_right_unchecked(vstring* str, size_t size) {
	str->size -= size;
}
static inline void vstring_remove_right(vstring* str, size_t size) {
	if (vstring_is_empty(str)) return;
	if (size > str->size) size = str->size;
	vstring_remove_right_unchecked(str, size);
}

static inline vstring vstring_duplicate_unchecked(const vstring* str) {
	return (vstring) {
		.data = str->data,
		.size = str->size
	};
}
static inline vstring vstring_duplicate(const vstring* str) {
	if (vstring_is_empty(str)) return VSTRING_EMPTY;
	return vstring_duplicate_unchecked(str);
}

static inline vstring vstring_copy_left_unchecked(const vstring* str, size_t size) {
	return (vstring) {
		.data = str->data,
		.size = size
	};
}
static inline vstring vstring_copy_left(const vstring* str, size_t size) {
	if (vstring_is_empty(str) || size == 0) return VSTRING_EMPTY;
	if (size > str->size) size = str->size;
	return vstring_copy_left_unchecked(str, size);
}

static inline vstring vstring_copy_right_unchecked(const vstring* str, size_t size) {
	return (vstring) {
		.data = str->data + str->size - size,
		.size = size
	};
}
static inline vstring vstring_copy_right(const vstring* str, size_t size) {
	if (vstring_is_empty(str) || size == 0) return VSTRING_EMPTY;
	if (size > str->size) size = str->size;
	return vstring_copy_right_unchecked(str, size);
}

static inline vstring vstring_copy_after_unchecked(const vstring* str, size_t start, size_t size) {
	return (vstring) {
		.data = str->data + start,
		.size = size
	};
}
static inline vstring vstring_copy_after(const vstring* str, size_t start, size_t size) {
	if (vstring_is_empty(str) || size == 0 || start >= str->size) return VSTRING_EMPTY;
	if (start + size > str->size) size = str->size - start;
	return vstring_copy_after_unchecked(str, start, size);
}

static inline bool vstring_has_prefix_unchecked(const vstring* str, const vstring* prefix) {
	for (size_t i = 0; i < prefix->size; i++)
		if (str->data[i] != prefix->data[i])
			return false;
	return true;
}
static inline bool vstring_has_prefix(const vstring* str, const vstring* prefix) {
	if (vstring_is_empty(prefix)) return true;
	if (vstring_is_empty(str)) return false;
	if (vstring_compare_unchecked(str, prefix) == 2) return false;
	return vstring_has_prefix_unchecked(str, prefix);
}

static inline bool vstring_has_suffix_unchecked(const vstring* str, const vstring* suffix) {
	for (size_t i = 0; i < suffix->size; i++)
		if (str->data[str->size - suffix->size + i] != suffix->data[i])
			return false;
	return true;
}
static inline bool vstring_has_suffix(const vstring* str, const vstring* suffix) {
	if (vstring_is_empty(suffix)) return true;
	if (vstring_is_empty(str)) return false;
	if (vstring_compare_unchecked(str, suffix) == 2) return false;
	return vstring_has_suffix_unchecked(str, suffix);
}

static inline size_t vstring_find_first_unchecked(const vstring* str, const vstring* search) {
	for (size_t i = 0; i < str->size; i++) {
		if (str->data[i] == search->data[0]) {
			if (search->size == 1) return i;
			bool is_valid = true;
			for (size_t search_i = 0; search_i < search->size; search_i++) 
				if (str->data[i + search_i] != search->data[search_i]) {
					is_valid = false;
					break;
				}
			if (is_valid) return i;
		}
	}
	return CSTRING_ERROR_NOT_FOUND;
}
static inline size_t vstring_find_first(const vstring* str, const vstring* search) {
	if (vstring_is_empty(search)) return CSTRING_ERROR_EMPTY;
	if (vstring_is_empty(str)) return CSTRING_ERROR_EMPTY;
	if (search->size > str->size) return CSTRING_ERROR_NOT_FOUND;
	return vstring_find_first_unchecked(str, search);
}

static inline size_t vstring_find_first_after_unchecked(const vstring* str, const vstring* search, size_t after) {
	for (size_t i = after; i < str->size; i++) {
		if (str->data[i] == search->data[0]) {
			if (search->size == 1) return i;
			bool is_valid = true;
			for (size_t search_i = 0; search_i < search->size; search_i++) 
				if (str->data[i + search_i] != search->data[search_i]) {
					is_valid = false;
					break;
				}
			if (is_valid) return i;
		}
	}
	return CSTRING_ERROR_NOT_FOUND;
}
static inline size_t vstring_find_first_after(const vstring* str, const vstring* search, size_t after) {
	if (vstring_is_empty(str)) return CSTRING_ERROR_EMPTY;
	if (vstring_is_empty(search)) return CSTRING_ERROR_EMPTY;
	if (search->size > str->size) return CSTRING_ERROR_NOT_FOUND;
	if (after >= str->size) return CSTRING_ERROR_OUT_OF_BOUNDS;
	return vstring_find_first_after_unchecked(str, search, after);
}

static inline size_t vstring_split_unchecked(const vstring* str, const vstring delimeter[], vstring* output, size_t output_items) {
	vstring str_copy = vstring_duplicate_unchecked(str);
	size_t output_index = 0;
	size_t finish = 0;
	while (finish != CSTRING_ERROR_NOT_FOUND && output_index < output_items) {
		finish = vstring_find_first_unchecked(&str_copy, delimeter);
		if (finish == CSTRING_ERROR_NOT_FOUND) continue;
		if (finish == 0) {
			vstring_remove_left_unchecked(&str_copy, delimeter->size);
			continue;
		}
		output[output_index] = vstring_copy_left_unchecked(&str_copy, finish);
		vstring_remove_left_unchecked(&str_copy, finish + delimeter->size);
		output_index++;
	}
	if (output_index == output_items - 1)
		output[output_index] = vstring_copy_left_unchecked(&str_copy, str_copy.size);
	return CSTRING_EXIT_SUCCESS;
}
static inline size_t vstring_split(const vstring* str, const vstring* delimeter, vstring output[], size_t output_items) {
	if (vstring_is_empty(delimeter)) return CSTRING_ERROR_EMPTY;
	if (vstring_is_empty(str)) return CSTRING_ERROR_EMPTY;
	if (output == NULL) return CSTRING_ERROR_ARRAY_NULL;
	if (output_items == 0) return CSTRING_ERROR_ARRAY_FULL;
	if (vstring_compare_unchecked(str, delimeter) == 2) {
		output[0] = vstring_duplicate_unchecked(str);
		return CSTRING_ERROR_NOT_FOUND;
	}
	return vstring_split_unchecked(str, delimeter, output, output_items);
}


static inline bstring bstring_from_unchecked(const char* str) {
	bstring builder = { .size = strlen(str) };
	strncat(builder.data, str, builder.size);
	return builder;
}
static inline bstring bstring_from(const char* str) {
	if (str == NULL) return BSTRING_EMPTY;
	if (bstring_is_full(strlen(str))) return BSTRING_EMPTY;
	return bstring_from_unchecked(str);
}

static inline bstring bstring_duplicate_unchecked(bstring* builder) {
	bstring new_builder;
	new_builder.size = builder->size;
	strncpy(new_builder.data, builder->data, builder->size);
	new_builder.data[builder->size] = '\0';
	return new_builder;
}
static inline bstring bstring_duplicate(bstring* builder) {
	if (bstring_is_empty(builder)) return BSTRING_EMPTY;
	return bstring_duplicate_unchecked(builder);
}

static inline void bstring_concat_unchecked(bstring* builder, const vstring* str) {
	strncat(builder->data, str->data, str->size);
	builder->size += str->size;
}
static inline size_t bstring_concat(bstring* builder, const vstring* str) {
	if (bstring_is_empty(builder)) return CSTRING_ERROR_EMPTY;
	if (vstring_is_empty(str)) return CSTRING_ERROR_EMPTY;
	if (bstring_is_full(builder->size + str->size)) return CSTRING_ERROR_OUT_OF_SPACE;
	bstring_concat_unchecked(builder, str);
	return CSTRING_EXIT_SUCCESS;
}

static inline void bstring_join_unchecked(bstring* builder, const vstring str[], const size_t str_count, const vstring* separator) {
	for (size_t i = 0; i < str_count; i++) {
		if (i != 0) bstring_concat(builder, separator);
		bstring_concat(builder, &str[i]);
	}
}
static inline size_t bstring_join(bstring* builder, const vstring str[], const size_t str_count, const vstring* separator) {
	if (bstring_is_empty(builder)) return CSTRING_ERROR_EMPTY;
	if (str == NULL) return CSTRING_ERROR_ARRAY_NULL;
	if (str_count == 0) return CSTRING_ERROR_ARRAY_FULL;
	if (bstring_is_full(builder->size + str->size)) return CSTRING_ERROR_OUT_OF_SPACE;
	bstring_join_unchecked(builder, str, str_count, separator);
	return CSTRING_EXIT_SUCCESS;
}
