#include "vm.h"
#include "snekobject.h"
#include "stack.h"

void vm_collect_garbage(vm_t *vm) {
  // ?
  mark(vm);
  trace(vm);
  sweep(vm);
}

void sweep(vm_t *vm) {
  // ?
  if(vm == NULL){
    return;
  }
  for(size_t i = 0; i < vm->objects->count; i++) {
    snek_object_t *obj = vm->objects->data[i];
    if(obj->isMarked) {
      obj->isMarked = false;
      continue;
    }else{
      vm->objects->data[i] = NULL;
    }
  }
  stack_remove_nulls(vm->objects);

  return;
}

void trace(vm_t *vm) {
  // ?
  stack_t *gray_objects;
  gray_objects = stack_new(8);

  if(gray_objects == NULL) {
    return;
  }
  for(int i = 0; i < vm->objects->count; i++) {
    snek_object_t *obj = vm->objects->data[i];
    if(obj->isMarked) {
      stack_push(gray_objects, obj);
    }
  }

  size_t i = 0;
  while(gray_objects->count > 0) {
    stack_pop(gray_objects);
    trace_blacken_object(gray_objects, gray_objects->data[i++]);
  }
  
  stack_free(gray_objects);

  return;
}

void trace_blacken_object(stack_t *gray_objects, snek_object_t *obj) {
  // ?
  if(gray_objects == NULL || obj == NULL) {
    return;
  }

  switch(obj->kind) {
    case INTEGER:
    case STRING:
    case FLOAT:
    break;
    case VECTOR3:
      trace_mark_object(gray_objects, obj->data.v_vector3.x);
      trace_mark_object(gray_objects, obj->data.v_vector3.y);
      trace_mark_object(gray_objects, obj->data.v_vector3.z);
    break;
    case ARRAY:
      snek_array_t arr= obj->data.v_array;
      for(size_t i = 0; i < arr.size; i++) {
        trace_mark_object(gray_objects, arr.elements[i]);
      }
    break;

    default:
    break;
  }
}

void trace_mark_object(stack_t *gray_objects, snek_object_t *obj) {
  // ?
  if(gray_objects == NULL || obj == NULL){
    return;
  }
  obj->isMarked = true;
  stack_push(gray_objects, obj);

  return;
}

void mark(vm_t *vm) {
  // ?
  if(vm == NULL) {
    return;
  }
  for(int i = 0; i < vm->frames->count; i++) {
    frame_t *frame = vm->frames->data[i];
    for(int j = 0; j< frame->references->count; j++) {
        snek_object_t *obj = frame->references->data[j];
        obj->isMarked = true;
    }
  }

  return;
}

void frame_reference_object(frame_t *frame, snek_object_t *obj) {
  // ?
  if(frame == NULL || obj == NULL) {
    exit(1);
  }
  stack_push(frame->references, obj);

  return;
}

void vm_free(vm_t *vm) {
  // ?
  if(vm == NULL) {
    return;
  }

  for(int i = 0; i< vm->frames->count; i ++) {
    frame_free(vm->frames->data[i]);
  }
  stack_free(vm->frames);

  for(int i = 0; i< vm->objects->count; i ++) {
    snek_object_free(vm->objects->data[i]);
  }
  stack_free(vm->objects);

  free(vm);
  return;
}

void vm_track_object(vm_t *vm, snek_object_t *obj) {
  // ?
  if(vm == NULL || obj == NULL){
    exit(1);
  }
  stack_push(vm->objects, obj);

  return;
}


void vm_frame_push(vm_t *vm, frame_t *frame) {
  // ?
    if(vm == NULL) {
    exit(1);
  }

  stack_push(vm->frames, frame);
  return;
}

frame_t *vm_frame_pop(vm_t *vm) {
  return stack_pop(vm->frames);
}

frame_t *vm_new_frame(vm_t *vm) {
  // ?
  if(vm == NULL) {
    return NULL;
  }

  frame_t *newFrame = (frame_t*)malloc(sizeof(struct StackFrame));
  if(newFrame == NULL) {
    return NULL;
  }

  newFrame->references = stack_new(8);
  stack_push(vm->frames, newFrame);
  
  return newFrame;
}

void frame_free(frame_t *frame) {
  // ?
  if(frame == NULL) {
    exit(1);
  }
  stack_free(frame->references);
  free(frame);

  return;
}

vm_t *vm_new() {
  // ?
  vm_t *newVm;
  newVm = (vm_t*)malloc(sizeof(struct VirtualMachine));
  if(newVm == NULL) {
    return NULL;
  }
  newVm->frames = stack_new(8);
  newVm->objects = stack_new(8);

  return newVm;
}
