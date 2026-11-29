// callsite
// external/bonsai_stdlib/src/work_queue.cpp:340:0

// def (poof_builtin.for_datatypes)
// external/bonsai_stdlib/src/work_queue.cpp:340:0






struct launch_terrain_gen_job_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, launch_terrain_gen_job_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_launch_terrain_gen_job_async_params;
  Result.work_queue_task_async_function_call.launch_terrain_gen_job_async_params = *Params;
  return Result;
}











struct check_occlusion_query_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, check_occlusion_query_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_check_occlusion_query_async_params;
  Result.work_queue_task_async_function_call.check_occlusion_query_async_params = *Params;
  return Result;
}



































































struct setup_shader_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, setup_shader_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_setup_shader_async_params;
  Result.work_queue_task_async_function_call.setup_shader_async_params = *Params;
  return Result;
}


























































struct allocate_texture_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, allocate_texture_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_allocate_texture_async_params;
  Result.work_queue_task_async_function_call.allocate_texture_async_params = *Params;
  return Result;
}




































struct finalize_shit_and_fuckin_do_stuff_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, finalize_shit_and_fuckin_do_stuff_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_finalize_shit_and_fuckin_do_stuff_async_params;
  Result.work_queue_task_async_function_call.finalize_shit_and_fuckin_do_stuff_async_params = *Params;
  return Result;
}









struct do_render_stuff_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, do_render_stuff_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_do_render_stuff_async_params;
  Result.work_queue_task_async_function_call.do_render_stuff_async_params = *Params;
  return Result;
}



struct compile_new_shader_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, compile_new_shader_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_compile_new_shader_async_params;
  Result.work_queue_task_async_function_call.compile_new_shader_async_params = *Params;
  return Result;
}























struct initialize_easing_function_visualizer_render_pass_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, initialize_easing_function_visualizer_render_pass_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_initialize_easing_function_visualizer_render_pass_async_params;
  Result.work_queue_task_async_function_call.initialize_easing_function_visualizer_render_pass_async_params = *Params;
  return Result;
}





























































struct teardown_shader_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, teardown_shader_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_teardown_shader_async_params;
  Result.work_queue_task_async_function_call.teardown_shader_async_params = *Params;
  return Result;
}
















































































































struct init_asset_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, init_asset_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_init_asset_async_params;
  Result.work_queue_task_async_function_call.init_asset_async_params = *Params;
  return Result;
}








struct render_to_texture_gpu_heap_allocation_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, render_to_texture_gpu_heap_allocation_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_render_to_texture_gpu_heap_allocation_async_params;
  Result.work_queue_task_async_function_call.render_to_texture_gpu_heap_allocation_async_params = *Params;
  return Result;
}
















struct draw_entities_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, draw_entities_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_draw_entities_async_params;
  Result.work_queue_task_async_function_call.draw_entities_async_params = *Params;
  return Result;
}

struct render_to_texture_gpu_mapped_element_buffer_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, render_to_texture_gpu_mapped_element_buffer_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_render_to_texture_gpu_mapped_element_buffer_async_params;
  Result.work_queue_task_async_function_call.render_to_texture_gpu_mapped_element_buffer_async_params = *Params;
  return Result;
}


struct make_texture__r_g_b_a_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, make_texture__r_g_b_a_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_make_texture__r_g_b_a_async_params;
  Result.work_queue_task_async_function_call.make_texture__r_g_b_a_async_params = *Params;
  return Result;
}






struct make_texture__r_g_b_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, make_texture__r_g_b_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_make_texture__r_g_b_async_params;
  Result.work_queue_task_async_function_call.make_texture__r_g_b_async_params = *Params;
  return Result;
}








































































































struct unmap_and_deallocate_p_b_o_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, unmap_and_deallocate_p_b_o_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_unmap_and_deallocate_p_b_o_async_params;
  Result.work_queue_task_async_function_call.unmap_and_deallocate_p_b_o_async_params = *Params;
  return Result;
}















struct wait_for_fence_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, wait_for_fence_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_wait_for_fence_async_params;
  Result.work_queue_task_async_function_call.wait_for_fence_async_params = *Params;
  return Result;
}






struct finalize_noise_values_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, finalize_noise_values_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_finalize_noise_values_async_params;
  Result.work_queue_task_async_function_call.finalize_noise_values_async_params = *Params;
  return Result;
}


























struct render_draw_list_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, render_draw_list_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_render_draw_list_async_params;
  Result.work_queue_task_async_function_call.render_draw_list_async_params = *Params;
  return Result;
}














































struct compile_shader_pair_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, compile_shader_pair_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_compile_shader_pair_async_params;
  Result.work_queue_task_async_function_call.compile_shader_pair_async_params = *Params;
  return Result;
}





















struct clear_framebuffers_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, clear_framebuffers_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_clear_framebuffers_async_params;
  Result.work_queue_task_async_function_call.clear_framebuffers_async_params = *Params;
  return Result;
}







struct request_terrain_readback_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, request_terrain_readback_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_request_terrain_readback_async_params;
  Result.work_queue_task_async_function_call.request_terrain_readback_async_params = *Params;
  return Result;
}







































struct recieve_terrain_readback_async_params;
link_internal work_queue_task
WorkQueueEntryAsyncFunction( work_queue *Queue, recieve_terrain_readback_async_params *Params )
{
  work_queue_task Result = {};
  Result.Queue = Queue;
  Result.Type = type_work_queue_task_async_function_call;
  Result.work_queue_task_async_function_call.Type = type_recieve_terrain_readback_async_params;
  Result.work_queue_task_async_function_call.recieve_terrain_readback_async_params = *Params;
  return Result;
}








