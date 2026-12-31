/* Restore one object or the complete vertex/normal stream of a model. */
#include "dd/dice.h"

static inline void restore_model_vertices(struct MIME_MODEL *model)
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

static inline void restore_model_normals(struct MIME_MODEL *model)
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

void restore_player_mime_object_vertices(int player, int object)
{
	restore_mime_object_vertices(&mime_models[player], object);
}

void restore_player_mime_model_normals(int player)
{
	restore_model_normals(&mime_models[player]);
}

void restore_first_mime_model_vertices(void)
{
	restore_model_vertices(&mime_models[0]);
}

void restore_first_mime_model_normals(void)
{
	restore_model_normals(&mime_models[0]);
}
