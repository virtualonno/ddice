/* Consecutive matched MIME helpers; enclosing original TU remains open. */
#include "dd/dice.h"

void restore_mime_object_vertices(struct MIME_MODEL *model, int object)
{
	int i;
	SVECTOR *src = model->vertices;
	SVECTOR *dst = model->objects[object].vertices;
	int count = model->objects[object].vertex_count;
	for (i = 0; i < count; i++)
		dst[i] = src[i];
}

void restore_all_mime_vertices(struct MIME_MODEL *model)
{
	int i, j, count = 0;
	int objects = model->count;
	SVECTOR *v = model->vertices;
	for (i = 0; i < objects; i++) {
		SVECTOR *dst = model->objects[i].vertices;
		v += count;
		count = model->objects[i].vertex_count;
		for (j = 0; j < count; j++)
			dst[j] = v[j];
	}
}

void restore_all_mime_normals(struct MIME_MODEL *model)
{
	int i, j, count = 0;
	int objects = model->count;
	SVECTOR *v = model->normals;
	for (i = 0; i < objects; i++) {
		SVECTOR *dst = model->objects[i].normals;
		v += count;
		count = model->objects[i].normal_count;
		for (j = 0; j < count; j++)
			dst[j] = v[j];
	}
}

void apply_vertex_mime_block(struct MIME_MODEL *model, struct MODEL_MIME *mime, int index, long weight)
{
	gteMIMefunc(model->objects[mime->blocks[index].object].vertices + mime->blocks[index].start,
		mime->blocks[index].delta, mime->blocks[index].count, weight);
}

void apply_zero_weight_vertex_mime_block(struct MIME_MODEL *model, struct MODEL_MIME *mime, int index)
{
	gteMIMefunc(model->objects[mime->blocks[index].object].vertices + mime->blocks[index].start,
		mime->blocks[index].delta, mime->blocks[index].count, 0);
}

void apply_weighted_vertex_mime_blocks(struct MIME_MODEL *model, struct MODEL_MIME *mime)
{
	int i;
	int count = mime->count;
	for (i = 0; i < count; i++) {
		SVECTOR *out = model->objects[mime->blocks[i].object].vertices + mime->blocks[i].start;
		SVECTOR *delta = mime->blocks[i].delta;
		long weight = mime->weights[i];
		if (weight)
			gteMIMefunc(out, delta, mime->blocks[i].count, weight);
	}
}

void apply_weighted_normal_mime_blocks(struct MIME_MODEL *model, struct MODEL_MIME *mime)
{
	VECTOR normal;
	int i;
	int count = mime->count;
	for (i = 0; i < count; i++) {
		SVECTOR *out = model->objects[mime->blocks[i].object].normals + mime->blocks[i].start;
		SVECTOR *delta = mime->blocks[i].delta;
		long weight = mime->weights[i];
		if (weight)
			gteMIMefunc(out, delta, mime->blocks[i].count, weight);
	}
}

void set_actor_animation_scale(int player, int index, long weight)
{
	restore_mime_object_vertices(&mime_models[player], player);
	apply_vertex_mime_block(&mime_models[player], &vertex_mimes[player], index, weight);
}

void reset_actor_vertex_mime_block(int player, int index)
{
	restore_mime_object_vertices(&mime_models[player], player);
	apply_zero_weight_vertex_mime_block(&mime_models[player], &vertex_mimes[player], index);
}

void rebuild_actor_mime_vertices(int player)
{
	restore_mime_object_vertices(&mime_models[player], player);
	apply_weighted_vertex_mime_blocks(&mime_models[player], &vertex_mimes[player]);
}

void apply_actor_normal_mime(int player)
{
	apply_weighted_normal_mime_blocks(&mime_models[player], &normal_mimes[player]);
}
