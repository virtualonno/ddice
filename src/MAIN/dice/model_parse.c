/* Consecutive matched filters and parsers; enclosing original TU is open. */
#include "dd/dice.h"

static struct MIME_FILTER mime_filters[5][22];
struct MIME_MODEL mime_models[5];
struct MODEL_MIME normal_mimes[5], vertex_mimes[5];
long blend_weights[5][22];
struct MIME_MODEL_OBJECT mime_model_objects[5][22];
struct MIME_BLOCK mime_normal_blocks[5][22], mime_vertex_blocks[5][22];
int mime_input_history[5][22][32];

/* The original 24-tap fixed-point MIME smoothing filter. */
static int mime_filter_coefficients[24] = {
	200, 325, 450, 475, 500, 475, 450, 375,
	300, 250, 200, 150, 100, 80, 55, 0,
	-50, -75, -100, -70, -40, -25, -10, -5
};

void init_mime_filters(void)
{
	int i, j, k;
	for (i = 0; i < 5; i++) {
		for (j = 0; j < 22; j++) {
			mime_filters[i][j].coefficients = mime_filter_coefficients;
			mime_filters[i][j].count = 24;
			mime_filters[i][j].input = 0;
			mime_filters[i][j].output = 0;
			for (k = 31; k >= 0; k--)
				mime_input_history[i][j][k] = 0;
		}
	}
}

void update_mime_blend_weights(int player, unsigned int frame)
{
	int i, j;
	for (i = 0; i < 22; i++) {
		mime_input_history[player][i][frame % mime_filters[player][i].count] = mime_filters[player][i].input;
		mime_filters[player][i].output = 0;
		for (j = 0; j < mime_filters[player][i].count; j++)
			mime_filters[player][i].output += mime_input_history[player][i][(frame - j) % mime_filters[player][i].count] * mime_filters[player][i].coefficients[j];
		mime_filters[player][i].output >>= 12;
	}
	for (i = 0; i < 22; i++)
		blend_weights[player][i] = mime_filters[player][i].output;
}

void set_mime_filter_input(int player, int channel, int value)
{
	mime_filters[player][channel].input = value;
}

void parse_mime_model_objects(unsigned long *data, struct MIME_MODEL *model)
{
	int i, count;
	data += 2;
	model->count = *data++;
	count = model->count;
	for (i = 0; i < count; i++) {
		model->objects[i].vertices = (SVECTOR *)*data++;
		model->objects[i].vertex_count = *data++;
		model->objects[i].normals = (SVECTOR *)*data++;
		model->objects[i].normal_count = *data++;
		model->objects[i].primitives = (u_long *)*data++;
		model->objects[i].primitive_count = *data++;
		model->objects[i].scale = *data++;
	}
}

void parse_mime_vertex_blocks(int object, unsigned long *data, struct MODEL_MIME *mime)
{
	int i, count;
	mime->count = *data++;
	count = mime->count;
	for (i = 0; i < count; i++) {
		data++;
		mime->blocks[i].object = object;
		mime->blocks[i].start = *data++;
		mime->blocks[i].count = *data++;
		mime->blocks[i].delta = (SVECTOR *)data;
		data += mime->blocks[i].count * 2;
	}
}

void parse_mime_normal_blocks(int object, unsigned long *data, struct MODEL_MIME *mime)
{
	int i, count;
	mime->count = *data++;
	count = mime->count;
	for (i = 0; i < count; i++) {
		data++;
		mime->blocks[i].object = object;
		mime->blocks[i].start = *data++;
		mime->blocks[i].count = *data++;
		mime->blocks[i].delta = (SVECTOR *)data;
		data += mime->blocks[i].count * 2;
	}
}

void copy_mime_model_vertices(struct MIME_MODEL *model, SVECTOR *buffer)
{
	int i, j, count = 0;
	SVECTOR *v = buffer;
	int objects = model->count;
	model->vertices = v;
	for (i = 0; i < objects; i++) {
		SVECTOR *src = model->objects[i].vertices;
		v += count;
		count = model->objects[i].vertex_count;
		for (j = 0; j < count; j++)
			v[j] = src[j];
	}
}

void copy_mime_model_normals(struct MIME_MODEL *model, SVECTOR *buffer)
{
	int i, j, count = 0;
	SVECTOR *v = buffer;
	int objects = model->count;
	model->normals = v;
	for (i = 0; i < objects; i++) {
		SVECTOR *src = model->objects[i].normals;
		v += count;
		count = model->objects[i].normal_count;
		for (j = 0; j < count; j++)
			v[j] = src[j];
	}
}

int init_mime_model(int num, unsigned long *model, unsigned long *vertex_data, unsigned long *normal_data, SVECTOR *vertex_buffer, SVECTOR *normal_buffer)
{
	mime_models[num].count = 1;
	mime_models[num].vertices = vertex_buffer;
	mime_models[num].normals = normal_buffer;
	mime_models[num].objects = mime_model_objects[num];
	vertex_mimes[num].count = 1;
	vertex_mimes[num].blocks = mime_vertex_blocks[num];
	vertex_mimes[num].weights = blend_weights[num];
	normal_mimes[num].count = 1;
	normal_mimes[num].blocks = mime_normal_blocks[num];
	normal_mimes[num].weights = blend_weights[num];
	parse_mime_model_objects(model, &mime_models[num]);
	if (vertex_data) {
		copy_mime_model_vertices(&mime_models[num], vertex_buffer);
		parse_mime_vertex_blocks(num, vertex_data, &vertex_mimes[num]);
	}
	/* kept: normal MIMe pass is switched off; removing it changes register allocation */
	if (0) {
		copy_mime_model_normals(&mime_models[num], normal_buffer);
		parse_mime_normal_blocks(num, normal_data, &normal_mimes[num]);
	}
	return vertex_mimes[num].count;
}
