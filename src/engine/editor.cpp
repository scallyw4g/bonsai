/* poof(block_array_c(edit_record, {32})) */
/* #include <generated/block_array_68RgtKNw.h> */

link_internal level_editor *
GetEditor()
{
  engine_resources *Engine = GetEngineResources();
  return &Engine->Editor;
}


link_internal void
LoadBrushFromFile(level_editor *Editor, file_traversal_node *FileNode, memory_arena *TempMemory)
{
  Assert(FileNode->Type == FileTraversalType_File);
  cs Filename = Concat(FileNode->Dir, CSz("/"), FileNode->Name, TempMemory);

  u8_cursor Bytes = BeginDeserialization(Filename, TempMemory);

  if (Bytes.Start)
  {
    world_edit_brush B = {};
    CopyString( FileNode->Name.Start, B.NameBuf, Min(umm(FileNode->Name.Count), umm(NameBuf_Len)));
    Editor->CurrentBrush = Upsert(B, &Editor->LoadedBrushes, &Global_PermMemory);

    if (Deserialize(&Bytes, Editor->CurrentBrush, &Global_PermMemory) == False)
    {
      SoftError("While deserializing brush (%S).", Filename);
      *Editor->CurrentBrush = {};
    }
  }

  FinalizeDeserialization(&Bytes);
}

link_internal void
LoadPrefabFromFile(level_editor *Editor, file_traversal_node *FileNode, memory_arena *TempMemory)
{
  Assert(FileNode->Type == FileTraversalType_File);
  cs Filename = Concat(FileNode->Dir, CSz("/"), FileNode->Name, TempMemory);

  u8_cursor Bytes = BeginDeserialization(Filename, TempMemory);

  if (Bytes.Start)
  {
    { // TODO(Jesse): We should make an operation that does a blank insert or
      // returns a pointer to the existing key
      prefab P = {};
      P.Name = CopyString(FileNode->Name, &Editor->Heap);
      Editor->SelectedPrefab = Upsert(P, &Editor->Prefabs, &Global_PermMemory);
    }

    if (Deserialize(&Bytes, Editor->SelectedPrefab, &Global_PermMemory) == False)
    {
      SoftError("While deserializing prefab (%S).", Filename);
      *Editor->SelectedPrefab = {};
    }
    else
    {
      Info("Prefab (%S) Deserialized", Editor->SelectedPrefab->Name);
    }

    Editor->SelectedPrefab->Name = CopyString(FileNode->Name, &Editor->Heap);
    Info("Prefab (%S) renamed", Editor->SelectedPrefab->Name);
  }

  FinalizeDeserialization(&Bytes);
}


link_internal void
DeselectEdit(level_editor *Editor, world_edit *Edit, world_edit_block_array_index *EditIndex)
{
  Assert(IsSelected(Edit) == True);

  auto I = IndexOfValue(&Editor->SelectedEditIndices, EditIndex);
  Assert(I.Index != INVALID_BLOCK_ARRAY_INDEX);
  RemoveUnordered(&Editor->SelectedEditIndices, I);
  Editor->EditInstanceDetailsIndex = {INVALID_BLOCK_ARRAY_INDEX};

  SetSelected(Edit, False);
}

link_internal void
DeselectAllEdits(level_editor *Editor)
{
  // NOTE(Jesse): This is janky as fuck, but we remove elements from the
  // SelectedEditIndices in DeselectEdit, so we have to loop from the tail end
  // of the array such that we don't skip elements when we remove stuff
  while (Editor->SelectedEditIndices.ElementCount > 0)
  {
    auto EI = GetPtr(&Editor->SelectedEditIndices, LastIndex(&Editor->SelectedEditIndices));
    auto EditPtr = GetPtr(&Editor->Edits, *EI );
    DeselectEdit(Editor, EditPtr, EI);
  }
}

link_internal void
SelectEdit(level_editor *Editor, world_edit *Edit, world_edit_block_array_index EditIndex, b32 MultiSelect = False)
{
  world_edit_block_array_index_block_array *SelectedEditIndices = &Editor->SelectedEditIndices;
  Assert(Edit);
  Assert(EditIndex.Index != INVALID_BLOCK_ARRAY_INDEX);

  if (MultiSelect)
  {
    if (IsSelected(Edit))
    {
#if 1
      DeselectEdit(Editor, Edit, &EditIndex);
#else
      ToggleSelected(Edit);

      auto I = IndexOfValue(SelectedEditIndices, &EditIndex);
      Assert(I.Index != INVALID_BLOCK_ARRAY_INDEX);
      RemoveUnordered(SelectedEditIndices, I);
      Editor->EditInstanceDetailsIndex = {INVALID_BLOCK_ARRAY_INDEX};
#endif
    }
    else
    {
      Assert(IsSelected(Edit) == False);
      ToggleSelected(Edit);

      Push(SelectedEditIndices, &EditIndex);
      Editor->EditInstanceDetailsIndex = EditIndex;
    }
  }
  else
  {
    DeselectAllEdits(Editor);
    Push(SelectedEditIndices, &EditIndex);
    Editor->EditInstanceDetailsIndex = EditIndex;

    Assert(IsSelected(Edit) == False);
    ToggleSelected(Edit);
  }

  Editor->Selection.Clicks  = 2;
  Editor->Selection.ModMode = SelectionModificationMode_Modify;
}


link_internal world_edit *
NewEdit(level_editor *Editor, world_edit_layer *Layer, world_edit_block_array_index *IndexOut = 0)
{
  world_edit_block_array_index Index = {};
  world_edit *Result = {};
  IterateOver(&Editor->Edits, Edit, EditIndex)
  {
    if (Edit->Flags & WorldEditFlag_Tombstone)
    {
      UnsetBitfield(u32, Edit->Flags, WorldEditFlag_Tombstone);
      Result = Edit;
      Index = EditIndex;
    }
  }

  if (Result == 0)
  {
    Result = Push(&Editor->Edits);
    Index = LastIndex(&Editor->Edits);
  }

  Result->InstanceEdits.Memory = Editor->Memory;

  Push(&Layer->EditIndices, &Index);

  if (IndexOut)
    *IndexOut = Index;

  // NOTE(Jesse): We clear the nodes on free, and if we allocated a new one it's
  // cleared, so we don't have to do this here.
  //
  // *Result = {};

  Assert(Result->InstanceEdits.Memory != 0);

  return Result;
}

link_internal world_edit *
DuplicateEdit(level_editor *Editor, world_edit_layer *Layer, world_edit *Edit, world_edit_block_array_index *IndexOut)
{
  world_edit_block_array_index DupIndex = {};
  auto *Duplicated = NewEdit(Editor, Layer, &DupIndex);
       *Duplicated = *Edit;

  SetSelected(Duplicated, False);

  *IndexOut = DupIndex;

  return Duplicated;
}


link_internal world_edit_layer *
NewLayer(level_editor *Editor)
{
  DeselectAllEdits(Editor);

  auto ResultIndex         = AtElements(&Editor->Layers);
  auto Result              = Push(&Editor->Layers);
       Result->EditIndices = WorldEditBlockArrayIndexBlockArray(Editor->Memory);

  cs DefaultName = FSz("layer_%d", Editor->NextLayerIndex++);
  CopyString(DefaultName.Start, Result->NameBuf, DefaultName.Count);

  Editor->SelectedLayerIndex = ResultIndex;

  return Result;
}

link_internal world_edit_layer *
GetOrCreateLayer(level_editor *Editor, cs Name)
{
  world_edit_layer *Result = 0;

  IterateOver(&Editor->Layers, Layer, LayerIndex)
  {
    cs ExistingName = CS(Layer->NameBuf);
    if (StringsMatch(ExistingName, Name))
    {
      Result = Layer;
      break;
    }
  }

  if (Result == 0)
  {
    Result = NewLayer(Editor);
    umm NameCount = Min(Name.Count, umm(NameBuf_Len));
    CopyString(Name.Start, Result->NameBuf, NameCount);
    Result->NameBuf[NameCount] = 0;
  }

  Assert(Result);
  return Result;
}

link_internal b32
InitEditor(level_editor *Editor)
{
  b32 Result = True;
  Editor->Memory = AllocateArena();
  Editor->Heap = InitHeap(Megabytes(32));

  Editor->Layers = WorldEditLayerBlockArray(Editor->Memory);
  Assert(Editor->NextLayerIndex == 0);

  Editor->AssetThumbnails = AssetThumbnailBlockArray(Editor->Memory);

  Editor->LoadedBrushes = Allocate_world_edit_brush_hashtable(128, Editor->Memory);
  Editor->Prefabs = Allocate_prefab_hashtable(128, Editor->Memory);

  {
    file_traversal_node_block_array Nodes = GetLexicographicallySortedListOfFilesInDirectory(CSz("brushes"), GetTranArena());
    IterateOver(&Nodes, Node, NodeIndex)
    {
      if (Node->Type == FileTraversalType_File)
      {
        LoadBrushFromFile(Editor, Node, GetTranArena());
      }
    }
  }

  {
    file_traversal_node_block_array Nodes = GetLexicographicallySortedListOfFilesInDirectory(CSz("prefabs"), GetTranArena());
    IterateOver(&Nodes, Node, NodeIndex)
    {
      if (Node->Type == FileTraversalType_File)
      {
        LoadPrefabFromFile(Editor, Node, GetTranArena());
      }
    }
  }



#if 0
  simple_brush Brushes[] = {
    {
      {CSz("Sphere")},
      {
        BrushSettings(  BrushLayerType_Shape, {},
                        ShapeLayer(  ShapeType_Sphere, {}, {}, {}, {}, {}, {}, {}),
                        {}, {}, {}, {}, {}, {}, {}, {}, {}, {} ),
      },
      0,
    }
  };

  Editor->SimpleBrushes.Memory = Editor->Memory;

  RangeIterator_t(umm, BrushIndex, ArrayCount(Brushes))
  {
    Push(&Editor->SimpleBrushes, Brushes+BrushIndex);
  }

#endif

  Editor->Edits.Memory = Editor->Memory;
  Editor->SelectedEditIndices.Memory = Editor->Memory;

  return Result;
}

link_internal void
DeinitEditor(level_editor *Editor)
{
  IterateOver(&Editor->AssetThumbnails, Thumb, Index)
  {
    DeleteTexture(&Thumb->Texture);
  }

  VaporizeArena(Editor->Memory);
  if (Editor->Heap.FirstBlock && !DeinitHeap(&Editor->Heap))
  {
    SoftError("Could not release the editor heap.");
  }
  *Editor = {};
}

link_internal b32
HardResetEditor(level_editor *Editor)
{
  DeinitEditor(Editor);

  // NOTE(Jesse): There are some default values in noise params that we want to reset to
  /* Clear(Editor); */

  b32 Result = InitEditor(Editor);
  return Result;
}

poof(block_array_c(asset_thumbnail, {8}))
#include <generated/block_array_c$asset_thumbnail.688856411$AY47tWrF.h>

link_weak ui_debug *
GetUiDebug()
{
  return &GetEngineResources()->EngineDebug.UiDebug;
}

poof(string_and_value_tables(visible_region_size))
#include <generated/string_and_value_tables$visible_region_size$NOyDHXgY.h>
poof(do_editor_ui_for_enum(visible_region_size))
#include <generated/do_editor_ui_for_enum$visible_region_size$2ao0jr7o.h>

poof(do_editor_ui_for_enum(brush_shape_type))
#include <generated/do_editor_ui_for_enum$brush_shape_type$FoQEpPl3.h>

poof(do_editor_ui_for_container(v3_cursor))
#include <generated/do_editor_ui_for_container$v3_cursor$H0tv7oRx.h>

/* poof(do_editor_ui_for_container(ui_toggle_hashtable)) */
/* #include <generated/do_editor_ui_for_container_ui_toggle_hashtable.h> */



link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, ui_id *Element, cs Name, u32 ParentHash, EDITOR_UI_FUNCTION_PROTO_DEFAULTS)
{
  PushColumn(Ui, CSz("Id"));
  PushColumn(Ui, FSz("%x", Element->E[0]));
  PushColumn(Ui, FSz("%x", Element->E[1]));
  PushColumn(Ui, FSz("%x", Element->E[2]));
  PushColumn(Ui, FSz("%x", Element->E[3]));
  PushNewRow(Ui);
}

link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, input_event **Element, cs Name, u32 ParentHash, EDITOR_UI_FUNCTION_PROTO_DEFAULTS)
{
  DoEditorUi(Ui, Window, *Element, Name, ParentHash, EDITOR_UI_FUNCTION_INSTANCE_NAMES);
}

link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, shader_uniform *Element, cs Name, u32 ParentHash, EDITOR_UI_FUNCTION_PROTO_DEFAULTS, base_ptr_relative_edit_block_array *UiChangeEvents = 0, ui_id *OutClickedFieldId = 0 )
{
#if 0
  if (Element)
  {
    if (ToggleButton(Ui, FSz("v %s", Element->Name), FSz("> %s", Element->Name), UiId(Window, "toggle shader_uniform", Element), EDITOR_UI_FUNCTION_INSTANCE_NAMES))
    {
      PushNewRow(Ui);

      PushTableStart(Ui);
      DoEditorUi(Ui, Window, &Element->Type, CSz("shader_uniform_type Type"), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
      switch (Element->Type)
      {
        InvalidCase(ShaderUniform_Undefined);

        case ShaderUniform_M4:        { DoEditorUi(Ui, Window, Element->M4, CSz("M4"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); } break;
        case ShaderUniform_V2:        { DoEditorUi(Ui, Window, Element->V2, CSz("V2"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); } break;
        case ShaderUniform_V3:        { DoEditorUi(Ui, Window, Element->V3, CSz("V3"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); } break;
        case ShaderUniform_S32:       { DoEditorUi(Ui, Window, Element->S32, CSz("S32"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); PushNewRow(Ui); } break;
        case ShaderUniform_U32:       { DoEditorUi(Ui, Window, Element->U32, CSz("U32"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); PushNewRow(Ui); } break;
        case ShaderUniform_R32:       { DoEditorUi(Ui, Window, Element->R32, CSz("R32"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); PushNewRow(Ui); } break;
        case ShaderUniform_Texture:   { DoEditorUi(Ui, Window, Element->Texture, CSz("Texture"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); } break;
        case ShaderUniform_Light:     { DoEditorUi(Ui, Window, Element->Light, CSz("Light"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); } break;
        case ShaderUniform_Camera:    { DoEditorUi(Ui, Window, Element->Camera, CSz("Camera"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); } break;
      }

      DoEditorUi(Ui, Window, &Element->ID, CSz("s32 ID"), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
      PushNewRow(Ui);
      DoEditorUi(Ui, Window, &Element->Count, CSz("u32 Count"), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
      PushNewRow(Ui);

      PushTableEnd(Ui);
      /* DoEditorUi(Ui, Window, Element->Next, CSz("shader_uniform Next"), EDITOR_UI_FUNCTION_INSTANCE_NAMES); */
    }

  }
  else
  {
    PushColumn(Ui, Name, EDITOR_UI_FUNCTION_INSTANCE_NAMES);
    PushColumn(Ui, CSz("(null)"), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
  }

  PushNewRow(Ui);
#else
  NotImplemented;
#endif
}
poof(do_editor_ui_for_container(shader_uniform_buffer))
#include <generated/do_editor_ui_for_container$shader_uniform_buffer$BIkEPwvW.h>

/* poof(do_editor_ui_for_compound_type(shader)) */
/* #include <generated/do_editor_ui_for_compound_type_shader.h> */

poof(do_editor_ui_for_container(shader_ptr_block_array))
#include <generated/do_editor_ui_for_container$shader_ptr_block_array$Q46vjEyO.h>



poof(do_editor_ui_for_compound_type(work_queue_task))
#include <generated/do_editor_ui_for_compound_type$work_queue_entry$r87rYcmY.h>

/* poof(do_editor_ui_for_compound_type(work_queue)) */
/* #include <generated/do_editor_ui_for_compound_type_work_queue.h> */

/* poof(do_editor_ui_for_compound_type(input_event)) */
/* #include <generated/do_editor_ui_for_compound_type_input_event.h> */

/* poof(do_editor_ui_for_compound_type(input)) */
/* #include <generated/do_editor_ui_for_compound_type_input.h> */

/* poof(do_editor_ui_for_compound_type(platform)) */
/* #include <generated/do_editor_ui_for_compound_type_platform.h> */

#if BONSAI_DEBUG_SYSTEM_API
poof(do_editor_ui_for_compound_type(debug_state))
#include <generated/do_editor_ui_for_compound_type$debug_state$DTGn62mo.h>
#endif

/* poof(do_editor_ui_for_compound_type(bonsai_stdlib)) */
/* #include <generated/do_editor_ui_for_compound_type_bonsai_stdlib.h> */










poof(string_and_value_tables(particle_spawn_type))
#include <generated/string_and_value_tables$particle_spawn_type$MOMsqFPv.h>

poof(string_and_value_tables(file_traversal_type))
#include <generated/string_and_value_tables$file_traversal_type$xST97gAt.h>

poof(string_and_value_tables(tone_mapping_type))
#include <generated/string_and_value_tables$tone_mapping_type$LADNEeZC.h>

poof(string_and_value_tables(engine_debug_view_mode))
#include <generated/string_and_value_tables$engine_debug_view_mode$BJ6cZi5c.h>


poof(do_editor_ui_for_enum(entity_state))
#include <generated/do_editor_ui_for_enum$entity_state$130A0VTn.h>

poof(do_editor_ui_for_enum(entity_behavior_flags))
#include <generated/do_editor_ui_for_enum$entity_behavior_flags$ZWCyeXqJ.h>

poof(do_editor_ui_for_enum(tone_mapping_type))
#include <generated/do_editor_ui_for_enum$tone_mapping_type$gWfSM4fB.h>




/* poof(do_editor_ui_for_compound_type(lighting_settings)) */
/* #include <generated/do_editor_ui_for_compound_type_lighting_settings.h> */

/* poof(do_editor_ui_for_compound_type(render_settings)) */
/* #include <generated/do_editor_ui_for_compound_type_render_settings.h> */

/* poof(do_editor_ui_for_compound_type(physics)) */
/* #include <generated/do_editor_ui_for_compound_type_physics.h> */

/* poof(do_editor_ui_for_compound_type(random_series)) */
/* #include <generated/do_editor_ui_for_compound_type_random_series.h> */

poof(do_editor_ui_for_enum(particle_spawn_type))
#include <generated/do_editor_ui_for_enum$particle_spawn_type$83OOkdI3.h>

/* poof(do_editor_ui_for_compound_type(particle)) */
/* #include <generated/do_editor_ui_for_compound_type_particle.h> */

/* poof(do_editor_ui_for_compound_type(particle_system)) */
/* #include <generated/do_editor_ui_for_compound_type_particle_system.h> */

/* poof(do_editor_ui_for_compound_type(keyframe)) */
/* #include <generated/do_editor_ui_for_compound_type_keyframe.h> */

/* poof(do_editor_ui_for_compound_type(animation)) */
/* #include <generated/do_editor_ui_for_compound_type_animation.h> */

/* poof(do_editor_ui_for_compound_type(vertex_material)) */
/* #include <generated/do_editor_ui_for_compound_type_vertex_material.h> */

/* poof(do_editor_ui_for_compound_type(bonsai_futex)) */
/* #include <generated/do_editor_ui_for_compound_type_bonsai_futex.h> */

/* poof(do_editor_ui_for_compound_type(untextured_3d_geometry_buffer)) */
/* #include <generated/do_editor_ui_for_compound_type_untextured_3d_geometry_buffer.h> */

#if 0
link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, geo_u3d **ElementP, cs Name, EDITOR_UI_FUNCTION_PROTO_DEFAULTS)
{
  if (ElementP)
  {
    DoEditorUi(Ui, Window, *ElementP, Name, EDITOR_UI_FUNCTION_INSTANCE_NAMES);
  }
  else
  {
    PushColumn(Ui, Name, EDITOR_UI_FUNCTION_INSTANCE_NAMES);
    PushColumn(Ui, CSz("(null)"), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
    PushNewRow(Ui);
  }
}
#endif

/* poof(do_editor_ui_for_compound_type(plane)) */
/* #include <generated/do_editor_ui_for_compound_type_plane.h> */

/* poof(do_editor_ui_for_compound_type(frustum)) */
/* #include <generated/do_editor_ui_for_compound_type_frustum.h> */

/* poof(do_editor_ui_for_compound_type(camera)) */
/* #include <generated/do_editor_ui_for_compound_type_camera.h> */

/* poof(do_editor_ui_for_compound_type(texture)) */
/* #include <generated/do_editor_ui_for_compound_type_texture.h> */

/* poof(do_editor_ui_for_compound_type(asset_thumbnail)) */
/* #include <generated/do_editor_ui_for_compound_type_asset_thumbnail.h> */

/* poof(do_editor_ui_for_compound_type(chunk_thumbnail)) */
/* #include <generated/do_editor_ui_for_compound_type_chunk_thumbnail.h> */




poof(
  for_datatypes(enum)
  func (enum_t)
  {
    enum_t.has_tag(gen_ui_toolbar)?
    {
      string_and_value_tables(enum_t)
      toolbar_for_enum(enum_t)
    }

    enum_t.has_tag(gen_string_and_value_tables)?
    {
      string_and_value_tables(enum_t)
    }

    enum_t.has_tag(do_editor_ui)?
    {
      do_editor_ui_for_enum(enum_t)
    }
  }
)
#include <generated/poof_builtin.for_datatypes$$nKfNwM11.h>



/* poof(do_editor_ui_for_compound_type(world_edit_brush)) */
/* #include <generated/do_editor_ui_for_compound_type_struct_world_edit_brush.h> */

poof(do_editor_ui_for_compound_type(world_edit_block_array_index))
#include <generated/do_editor_ui_for_compound_type$world_edit_block_array_index$rhbHoDpW.h>

poof(do_editor_ui_for_container(world_edit_block_array_index_block_array))
#include <generated/do_editor_ui_for_container$world_edit_block_array_index_block_array$BkcBkRfR.h>

poof(do_editor_ui_for_enum(chunk_flag))
#include <generated/do_editor_ui_for_enum$chunk_flag$jDnJ50DH.h>

poof(do_editor_ui_for_compound_type(voxel))
#include <generated/do_editor_ui_for_compound_type$voxel$LWjauvvB.h>

poof(do_editor_ui_for_compound_type(voxel_lighting))
#include <generated/do_editor_ui_for_compound_type$voxel_lighting$qRWiXOd0.h>

poof(do_editor_ui_for_compound_type(chunk_data))
#include <generated/do_editor_ui_for_compound_type$chunk_data$rEJ7GF5Y.h>

/* poof(do_editor_ui_for_compound_type(vox_data)) */
/* #include <generated/do_editor_ui_for_compound_type_vox_data.h> */

poof(do_editor_ui_for_compound_type(gpu_element_buffer_handles))
#include <generated/do_editor_ui_for_compound_type$gpu_element_buffer_handles$abvrwpkZ.h>

poof(do_editor_ui_for_compound_type(gpu_mapped_element_buffer))
#include <generated/do_editor_ui_for_compound_type$gpu_mapped_element_buffer$Mj2VyOPL.h>

poof(do_editor_ui_for_compound_type(lod_element_buffer))
#include <generated/do_editor_ui_for_compound_type$lod_element_buffer$5bUE0Bdi.h>

poof(do_editor_ui_for_compound_type(model))
#include <generated/do_editor_ui_for_compound_type$model$xLM1D1Tx.h>

poof(do_editor_ui_for_container(model_buffer))
#include <generated/do_editor_ui_for_container$model_buffer$CK0ZyA6E.h>

poof(do_editor_ui_for_enum(file_traversal_type))
#include <generated/do_editor_ui_for_enum$file_traversal_type$BldDLlPL.h>

poof(do_editor_ui_for_compound_type(file_traversal_node))
#include <generated/do_editor_ui_for_compound_type$file_traversal_node$JAIFAGAX.h>

// @dirty_entity_P_format_hack
//
link_internal void
DoEditorUi_entity_P(renderer_2d *Ui, window_layout *Window, entity *Element, cs Name, u32 ParentHash, ui_render_params *Params = &DefaultUiRenderParams_Column, base_ptr_relative_edit_block_array *ChangeRecords = 0 )
{
  DoEditorUi(Ui, Window, &Element->P.WorldP, CSz("WorldP"), ParentHash, Params, ChangeRecords);
  DoEditorUi(Ui, Window, &Element->P.Offset, CSz("Offset"), ParentHash, Params, ChangeRecords, 0, 0.f, 32.f);
}

poof(do_editor_ui_for_compound_type(entity_id))
#include <generated/do_editor_ui_for_compound_type$entity_id$eZQ7EeRW.h>

poof(do_editor_ui_for_compound_type(entity))
#include <generated/do_editor_ui_for_compound_type$entity$EVPFNCWl.h>


poof(do_editor_ui_for_container(entity_ptr_block_array))
#include <generated/do_editor_ui_for_container$entity_ptr_block_array$nEN7IW0G.h>

/* poof(do_editor_ui_for_compound_type(world_chunk)) */
/* #include <generated/do_editor_ui_for_compound_type_world_chunk.h> */

/* poof(do_editor_ui_for_compound_type(octree_node)) */
/* #include <generated/do_editor_ui_for_compound_type_octree_node.h> */

poof(do_editor_ui_for_compound_type(world))
#include <generated/do_editor_ui_for_compound_type$world$84HCFkBh.h>

// NOTE(Jesse): Had to hack this slightly because the asset_load_state on Enitity is marked volatile
poof(do_editor_ui_for_enum(asset_load_state))
#include <generated/do_editor_ui_for_enum_asset_load_state.h>

poof(do_editor_ui_for_compound_type(asset_id))
#include <generated/do_editor_ui_for_compound_type$asset_id$1FqeYZgf.h>

poof(string_and_value_tables(asset_type))
#include <generated/string_and_value_tables$asset_type$iuKG3B5f.h>
poof(do_editor_ui_for_enum(asset_type))
#include <generated/do_editor_ui_for_enum$asset_type$NauppDa3.h>

poof(do_editor_ui_for_compound_type(asset))
#include <generated/do_editor_ui_for_compound_type$asset$fiWUlvUG.h>

poof(do_editor_ui_for_compound_type(collision_event))
#include <generated/do_editor_ui_for_compound_type$collision_event$fjSKRVr0.h>

poof(do_editor_ui_for_compound_type(entity_position_info))
#include <generated/do_editor_ui_for_compound_type$entity_position_info$k6heAyoS.h>




link_internal void
DoWorldEditBrushPicker(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash);

link_internal void
DoWorldEditOpFlagsUi(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents, ui_id *OutClickedFieldId);

link_internal void
DoBrushLayerBlendModeUi(renderer_2d *Ui, window_layout *Window, layer_settings *Element, u32 ParentHash, ui_render_params *Params, base_ptr_relative_edit_block_array *UiChangeEvents, ui_id *OutClickedFieldId);

poof(
  for_datatypes(struct)
  func (struct_t)
  {
    struct_t.has_tag(do_editor_ui)?
    {
      struct_t.has_tag(collection)?
      {
        do_editor_ui_for_container(struct_t)
      }
      {
        do_editor_ui_for_compound_type(struct_t)
      }
    }
  }
)
#include <generated/poof_builtin.for_datatypes$$ROoOvUx2.h>



poof(do_editor_ui_for_enum(engine_debug_view_mode))
#include <generated/do_editor_ui_for_enum$engine_debug_view_mode$LlNpTWSr.h>

poof(do_editor_ui_for_enum(resolution_setting))
#include <generated/do_editor_ui_for_enum$resolution_setting$s5x1bpJ4.h>

poof(do_editor_ui_for_enum(shader_language_setting))
#include <generated/do_editor_ui_for_enum$shader_language_setting$wxcirLc9.h>


link_internal rect3i
ModifySelectionAABB(rect3 *SelectionRegion, v3i UpdateVector, face_index Face, world_edit_selection_mode Mode)
{
  rect3i Result = Rect3i(SelectionRegion);
  Assert(SelectionRegion->Min <= SelectionRegion->Max);

  switch (Mode)
  {
    InvalidCase(SelectionMode_Noop);

    case SelectionMode_ResizeAllAxies:
    {
      Result.Max += UpdateVector;
      Result.Min -= UpdateVector;
    } break;

    case SelectionMode_ResizeBothLinearAxies:
    {
      Result.Max += UpdateVector;
      Result.Min -= UpdateVector;
    } break;

    case SelectionMode_ResizeSingleLinearAxis:
    {
      switch (Face)
      {
        InvalidCase(FaceIndex_None);

        case FaceIndex_Top:
        case FaceIndex_Right:
        case FaceIndex_Front:
        {
          Result.Max += UpdateVector;
        } break;

        case FaceIndex_Bot:
        case FaceIndex_Back:
        case FaceIndex_Left:
        {
          Result.Min += UpdateVector;
        } break;
      }
    } break;

    case SelectionMode_TranslateLinear:
    case SelectionMode_TranslatePlanar:
    {
      Result.Max += UpdateVector;
      Result.Min += UpdateVector;
    } break;
  }

  auto MinP = Min(Result.Min, Result.Max);
  auto MaxP = Max(Result.Min, Result.Max);

  Result.Min = MinP;
  Result.Max = MaxP;
  return Result;
}

link_internal v3
GetMin(v3 *SelectionRegion)
{
  v3 Result = Min(SelectionRegion[0], SelectionRegion[1]);
  return Result;
}

link_internal v3
GetMax(v3 *SelectionRegion)
{
  v3 Result = Max(SelectionRegion[0], SelectionRegion[1]) + 1;
  return Result;
}

link_internal v3
ConstrainUpdateVector(v3 UpdateVector, face_index Face, world_edit_selection_mode SelectionMode)
{
  v3 Result = UpdateVector;

  switch (SelectionMode)
  {
    case SelectionMode_Noop: { } break;

    case SelectionMode_ResizeAllAxies:
    {
      v3 Constraint = NormalForFace(Face);
      v3 SingleChannel = UpdateVector*Constraint;
      r32 MaxChannel = Max(Max(SingleChannel.r, SingleChannel.b), SingleChannel.g);
      if (MaxChannel == 0) { MaxChannel = Min(Min(SingleChannel.r, SingleChannel.g), SingleChannel.b); }
      Result = V3(MaxChannel);
    } break;

    case SelectionMode_ResizeBothLinearAxies:
    {
      v3 Constraint = NormalForFace(Face);
      Result *= Constraint;
    } break;

    case SelectionMode_TranslateLinear:
    case SelectionMode_ResizeSingleLinearAxis:
    {
      v3 Constraint = Abs(NormalForFace(Face));
      Result *= Constraint;
    } break;

    case SelectionMode_TranslatePlanar:
    {
      v3 Constraint = Abs(NormalForFace(Face)-1.f);
      Result *= Constraint;
    } break;
  }

  return Result;
}

link_internal void
HighlightFace(engine_resources *Engine, face_index Face, aabb SelectionAABB, r32 InsetWidth, v3 RGBHighlightColor, r32 HiThickness)
{
  v3 SelectionAABBRadius = GetRadius(&SelectionAABB);
  switch (Face)
  {
    InvalidCase(FaceIndex_None);

    case FaceIndex_Top:
    {
      v3 HighlightInset = V3(InsetWidth, InsetWidth, 0.f);
      v3 MinHiP = SelectionAABB.Min + (SelectionAABBRadius*V3(0.f, 0.f, 2.f)) + HighlightInset;
      v3 MaxHiP = SelectionAABB.Max - HighlightInset;
      DEBUG_DrawSimSpaceAABB(Engine, MinHiP, MaxHiP, RGBHighlightColor, HiThickness );
    } break;

    case FaceIndex_Bot:
    {
      v3 HighlightInset = V3(InsetWidth, InsetWidth, 0.f);
      v3 MinHiP = SelectionAABB.Min + HighlightInset;
      v3 MaxHiP = SelectionAABB.Max - (SelectionAABBRadius*V3(0.f, 0.f, 2.f)) - HighlightInset;
      DEBUG_DrawSimSpaceAABB(Engine, MinHiP, MaxHiP, RGBHighlightColor, HiThickness );
    } break;

    case FaceIndex_Left:
    {
      v3 HighlightInset = V3(0.f, InsetWidth, InsetWidth);
      v3 MinHiP = SelectionAABB.Min + HighlightInset;
      v3 MaxHiP = SelectionAABB.Max - (SelectionAABBRadius*V3(2.f, 0.f, 0.f)) - HighlightInset;
      DEBUG_DrawSimSpaceAABB(Engine, MinHiP, MaxHiP, RGBHighlightColor, HiThickness );
    } break;

    case FaceIndex_Right:
    {
      v3 HighlightInset = V3(0.f, InsetWidth, InsetWidth);
      v3 MinHiP = SelectionAABB.Min + (SelectionAABBRadius*V3(2.f, 0.f, 0.f)) + HighlightInset;
      v3 MaxHiP = SelectionAABB.Max - HighlightInset;
      DEBUG_DrawSimSpaceAABB(Engine, MinHiP, MaxHiP, RGBHighlightColor, HiThickness );
    } break;

    case FaceIndex_Back:
    {
      v3 HighlightInset = V3(InsetWidth, 0.f, InsetWidth);
      v3 MinHiP = SelectionAABB.Min + HighlightInset;
      v3 MaxHiP = SelectionAABB.Max - (SelectionAABBRadius*V3(0.f, 2.f, 0.f)) - HighlightInset;
      DEBUG_DrawSimSpaceAABB(Engine, MinHiP, MaxHiP, RGBHighlightColor, HiThickness );
    } break;

    case FaceIndex_Front:
    {
      v3 HighlightInset = V3(InsetWidth, 0.f, InsetWidth);
      v3 MinHiP = SelectionAABB.Min + (SelectionAABBRadius*V3(0.f, 2.f, 0.f)) + HighlightInset;
      v3 MaxHiP = SelectionAABB.Max - HighlightInset;
      DEBUG_DrawSimSpaceAABB(Engine, MinHiP, MaxHiP, RGBHighlightColor, HiThickness );
    } break;
  }
}

link_internal void
UpdateSelectionStateForFrame( ray *MouseRay,
    camera *Camera,
    hotkey_settings *Hotkeys,
        world_edit_selection_mode  SelectionMode,
     selection_modification_state *SelectionState)
{
  v3 Normal = NormalForFace(SelectionState->ClickedFace);
  v3 PlaneN = {};

  switch (SelectionMode)
  {
    case SelectionMode_Noop: { return; }

    case SelectionMode_TranslateLinear:
    case SelectionMode_ResizeSingleLinearAxis:
    case SelectionMode_ResizeBothLinearAxies:
    case SelectionMode_ResizeAllAxies:
    {
      v3 PerpN = Cross(Normal, Camera->Front);
      PlaneN   = Cross(Normal, PerpN);
    } break;

    case SelectionMode_TranslatePlanar:
    {
      PlaneN = Normal;
    } break;
  }

  f32 tRay = {};
  if (Intersect(PlaneN, SelectionState->ClickedP[0], MouseRay->Origin, MouseRay->Dir, &tRay))
  {
    v3 PlaneIntersect = MouseRay->Origin + (MouseRay->Dir*tRay);
    /* DEBUG_HighlightVoxel(Engine, PlaneIntersect, RED); */
    if (Hotkeys->Primary->Pressed)
    {
      SelectionState->ClickedP[1] = PlaneIntersect;
    }
  }
}

link_internal rect3i
DoSelectonModification( engine_resources *Engine,
                        ray *MouseRay,
                        world_edit_selection_mode SelectionMode,
                        selection_modification_state *SelectionState,
                        aabb SelectionAABB,
                        v3 *Diff = 0)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  v3 RoughUpdateVector = (SelectionState->ClickedP[1] - SelectionState->ClickedP[0]);

  v3 UpdateVector = ConstrainUpdateVector(RoughUpdateVector, SelectionState->ClickedFace, SelectionMode);
  rect3i Result  = ModifySelectionAABB(&SelectionAABB, V3i(UpdateVector), SelectionState->ClickedFace, SelectionMode);

  if (Diff)
  {
    *Diff = UpdateVector;
  }

  Assert(Result.Min <= Result.Max);
  return Result;
}

#if 1
link_internal interactable_handle
InteractWithThumbnailTexture(engine_resources *Engine, renderer_2d *Ui, window_layout *Window, const char* InteractionString, asset_thumbnail *Thumb)
{
  texture *Texture = &Thumb->Texture;
  camera  *ThumbCamera  = &Thumb->Camera;

  // TODO(Jesse)(leak): How do we deallocate these on hard reset?
  // @hard_reset_texture_memory
  if (Texture->ID == 0 && Texture->Queued == False)
  {
    Assert(Texture->Dim > V2i(0));
    Texture->Queued = True;
    /* PushBonsaiRenderCommandAllocateTexture(&Engine->Plat->RenderQ, Texture); */
    Assert(Texture->DebugName.Start);
    *Texture = MakeTexture_RGB(V2i(256), 0, CSz("NoisePreviewTexture"));
    StandardCamera(ThumbCamera, 10000.f, 500.f, 30.f);
  }

  interactable_handle B = PushButtonStart(Ui, UiId(Window, InteractionString, Cast(void*, Thumb)));
    u32 Index = StartColumn(Ui, &DefaultUiRenderParams_Blank);
      PushTexturedQuad(Ui, Texture, V2(Texture->Dim), zDepth_Text);
    EndColumn(Ui, Index);
  PushButtonEnd(Ui);

  v2 MouseDP = {};
  r32 CameraZDelta = {};
  if (Pressed(Ui, &B))
  {
    Ui->RequestedForceCapture = True;
    v2 MouseDelta = GetMouseDelta(&GetEngineResources()->Stdlib.Plat);
    if (Ui->Input->LMB.Pressed) { MouseDP = MouseDelta*2.f; }
    if (Ui->Input->RMB.Pressed) { CameraZDelta += MouseDelta.y*2.f; }
  }
  UpdateGameCamera(GetWorld(), Engine->Stdlib.Plat.ScreenDim, MouseDP, CameraZDelta, {}, ThumbCamera, 0.f);

  /* if (Ui->Input->LMB.Pressed == False && Hover(Ui, &B)) { PushTooltip(Ui, ToString(Texture)); } */

  return B;
}
#endif


link_internal v3
GetHotVoxelForEditMode(engine_resources *Engine, world_edit_blend_mode WorldEditMode)
{
  v3 Result = Floor(GetSimSpaceP(Engine->World, &Engine->MousedOverVoxel.Value, PickedVoxel_FirstFilled));
  return Result;
}

#if 0
link_internal void
BrushSettingsForNoiseBrush(engine_resources *Engine, window_layout *Window, noise_layer *Layer)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  PushTableStart(Ui);
    if (SelectionComplete(Editor->Selection.Clicks))
    {
      DoEditorUi(Ui, Window, &Layer->Type, CSz("NoiseType"), &DefaultUiRenderParams_Generic);
      PushTableStart(Ui); // TODO(Jesse): Necessary?
        switch (Layer->Type)
        {
          case NoiseType_White:
          {
            DoEditorUi(Ui, Window, &Layer->White, CSz(""));
          } break;

          case NoiseType_Perlin:
          {
            DoEditorUi(Ui, Window, &Layer->Perlin, CSz(""));
          } break;

          case NoiseType_Voronoi:
          {
            DoEditorUi(Ui, Window, &Layer->Voronoi, CSz(""));
          } break;
        }
      PushTableEnd(Ui);
    }
    else
    {
      PushColumn(Ui, CSz("Make a selection to use Noise Brush"));
      PushNewRow(Ui);
    }
  PushTableEnd(Ui);
}
#endif

link_internal cs
GetFilenameForBrush(cs Name, s32 Version = 0)
{
  cs Result;

  if (EndsWith(Name, CSz(".brush"))) { Name.Count -= 6; }

  if (Version)
  {
    Result = FCS(CSz("brushes/%S.%d.brush\0"), Name, Version);
  }
  else
  {
    Result = FCS(CSz("brushes/%S.brush\0"), Name);
  }

  return Result;
}

link_internal void
SaveBrush(world_edit_brush *Brush, const char *FilenameZ)
{
  ZeroMemory(Brush->NameBuf, NameBuf_Len);
  cs BrushNameBuf = CS(Brush->NameBuf, NameBuf_Len);

  cs BrushBasename = Basename(CS(FilenameZ));
  CopyString(&BrushBasename, &BrushNameBuf);

  u8_cursor_block_array OutputStream = BeginSerialization();
  Serialize(&OutputStream, Brush);

  if (FinalizeSerialization(&OutputStream, FilenameZ) == False)
  {
    SoftError("Unable to serialize brush (%s) to file (%s).", Brush->NameBuf, FilenameZ);
  }
}


link_internal void
NewBrush(world_edit_brush *Brush)
{
  cs BrushNameBuf = CS(Brush->NameBuf, NameBuf_Len);

  ZeroMemory(Brush->NameBuf, NameBuf_Len);

  cs Src = CSz("_untitled.brush");
  CopyString(&Src, &BrushNameBuf);

  brush_layer *Layers =  Brush->Layers;
  RangeIterator(LayerIndex, MAX_BRUSH_LAYERS)
  {
    brush_layer *Layer = Layers + LayerIndex;
    Layer->Settings = {};
  }

  Brush->LayerCount = 1;
}

link_internal world_edit_brush
NewBrush()
{
  world_edit_brush Brush = {};
  NewBrush(&Brush);
  return Brush;
}

link_internal cs
GetBrushLayerUiText(layer_settings *Settings, memory_arena *TempMem)
{
  cs LayerType = ToStringPrefixless(Settings->Type);
  cs SubType = {};
  switch (Settings->Type)
  {
    case BrushLayerType_Brush: { SubType = Settings->Brush ? CS(Settings->Brush->NameBuf) : CSz("null"); } break;
    case BrushLayerType_Noise: { SubType = ToStringPrefixless(Settings->Noise.Type); } break;
    case BrushLayerType_Shape: { SubType = ToStringPrefixless(Settings->Shape.Type); } break;
  }

  return FSz("%S(%S)", LayerType, SubType);
}

link_internal void
DoColorSwatch(renderer_2d *Ui, v2 QuadDim, v3 RGB)
{
  ui_style Style = FlatUiStyle(RGB);
  PushUntexturedQuad(Ui, {}, QuadDim, zDepth_Text, &Style, {} );
}

struct ui_action_result
{
  ui_editor_action Action;
  ui_id Id;
};

link_internal ui_action_result
DoEditorActionsButtons(renderer_2d *Ui, window_layout *Window, ui_id BaseId, u32 EnabledBits, ui_style *FStyleOverride = 0)
{
  // Why would we ever call this if we didn't wanna draw anything?
  Assert(EnabledBits);

  ui_toggle_button_handle ButtonHandles[UiEditorAction_Count];

  u32 ButtonCount = 0;
  RangeIterator(Action, UiEditorAction_Count)
  {
    if ( EnabledBits & (1<<Action) )
    {
      ButtonHandles[ButtonCount++] = ButtonHandleForEnumValue(Ui, ui_editor_action(Action), BaseId);
    }
  }
  Assert(ButtonCount == CountBitsSet_Kernighan(EnabledBits));

  ui_toggle_button_handle_buffer ButtonBuffer = {
    ButtonCount,
    ButtonHandles
  };

  ui_editor_action Action = UiEditorAction_NoAction;

  ui_toggle_button_group Result = {};
  Result.Ui = Ui;
  Result.Flags = ui_toggle_button_group_flags(ToggleButtonGroupFlags_TypeClickButton | ToggleButtonGroupFlags_NoNewRow);
  Result.Buttons = ButtonBuffer;
  Result.EnumStorage = Cast(u32*, &Action);

  auto Params = DefaultUiRenderParams_Button;
  if (FStyleOverride)
  {
    Params.FStyle = FStyleOverride;
  }

  DrawButtonGroup(&Result, {}, &Params, &DefaultUiRenderParams_Toolbar);

  Assert(IsValid(Action));

  return {Action, Result.ClickedId};
}


#if 0
link_internal edit_record 
InstanceEditFromChangeRecord( world_edit_brush *Brush,
                base_ptr_relative_edit *ChangeRecord )
{
  edit_record Result = {
    *ChangeRecord,
    Cast(u64, Brush),
  };

  // NOTE(Jesse): The base_ptr_relative_edit comes in with the Value
  // field set to whatever the previous value was.  For Instance edits, we
  // actually want to record what the Current value is, so we do that swap here
  //
  // @semantics_of_primitive_value_changed_record::Value
  Result.UiEditRecord.Value = GetCurrentValue(u64(Brush), ChangeRecord);

  return Result;
}
#endif

link_internal void
ApplyInstanceEdits(world_edit_brush *Brush, base_ptr_relative_edit_block_array *Edits)
{
  IterateOver(Edits, Edit, EditIndex)
  {
    ApplyChangeRecord(u64(Brush), Edit);
  }
}

link_internal void
DoEditInstanceDetailsWindow( engine_resources *Engine,
                                   world_edit *Edit,
                                window_layout *BrushSettingsWindow )
{
  UNPACK_ENGINE_RESOURCES(Engine);

  memory_arena *TranArena = GetTranArena();

  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(u32(u64(BrushSettingsWindow)));

  // Track which field was clicked in the UI
  ui_id ClickedFieldId = {};

  if (Edit && Edit->Brush)
  {
    world_edit_brush BrushInstance = *Edit->Brush;

    // The UI records changes directly into the edit's existing InstanceEdits
    base_ptr_relative_edit_block_array *UiChangeEvents = &Edit->InstanceEdits;
    UiChangeEvents->BasePtr = Cast(u64, &BrushInstance);
    ClearChangeFlags(UiChangeEvents);

    // Must come before drawing so the UI reflects (and styles) the edited values
    ApplyInstanceEdits(&BrushInstance, &Edit->InstanceEdits);

    {

      {
        PushNewRow(Ui);
        PushNewRow(Ui);
        PushTableStart(Ui);

        {
          PushColumn(Ui, CSz("BrushName"));
          PushColumn(Ui, CS(BrushInstance.NameBuf));
          PushNewRow(Ui);
        }

        {
          ui_render_params BlendParams = EditedParamsIfChanged(UiChangeEvents, &BrushInstance.BrushBlendMode, &DefaultUiRenderParams_Generic);
          /* ui_render_params SmoothingParams = EditedParamsIfChanged(UiChangeEvents, &BrushInstance.Smoothing,      &DefaultUiRenderParams_Generic); */
          /* ui_render_params RotationParams  = EditedParamsIfChanged(UiChangeEvents, &Edit->Rotation,               &DefaultUiRenderParams_Generic); */
          DoEditorUi(Ui, BrushSettingsWindow, &BrushInstance.BrushBlendMode, CSz("Blend"), ThisHash, &BlendParams, UiChangeEvents, &ClickedFieldId);
          /* DoEditorUi(Ui, BrushSettingsWindow, &BrushInstance.Smoothing,      CSz("Smoothing"), ThisHash, &SmoothingParams, UiChangeEvents, &ClickedFieldId); */
          /* DoEditorUi(Ui, BrushSettingsWindow, &Edit->Rotation,               CSz("Rotation"),  ThisHash, &RotationParams,  UiChangeEvents, &ClickedFieldId); */
        }

        PushTableEnd(Ui);

        {
          PushNewRow(Ui);
          PushColumn(Ui, FSz(" ----- LAYERS (%d/%d)  -----", BrushInstance.LayerCount, MAX_BRUSH_LAYERS), &DefaultUiRenderParams_Generic);
          PushNewRow(Ui);
          PushNewRow(Ui);
        }

      }

      {
        s32 EditLayerIndex = 0;

        PushTableStart(Ui);

        brush_layer *BrushLayers = BrushInstance.Layers;
        RangeIterator(LayerIndex, BrushInstance.LayerCount)
        {
          brush_layer *BrushLayer = BrushLayers + LayerIndex;

          ui_id ToggleId = UiId(BrushSettingsWindow, "brush_layer toggle interaction", ThisHash, u32(LayerIndex));


          ui_id BaseId = UiId(BrushSettingsWindow, BrushLayer, 0, 0);

          u32 EyeIcon = (BrushLayer->Settings.Flags & WorldEditOpFlag_Disabled)?  (1<<UiEditorAction_Show) : (1<<UiEditorAction_Hide);
          u32 IconBits = EyeIcon;

          ui_action_result BrushActionResult = DoEditorActionsButtons(Ui, BrushSettingsWindow, BaseId, IconBits);

          switch (BrushActionResult.Action)
          {
            InvalidDefaultCase;

            case UiEditorAction_NoAction: break;

            case UiEditorAction_Show:
            case UiEditorAction_Hide:
            {
              MaybePushChangeRecord(UiChangeEvents, Cast(u32*, &BrushLayer->Settings.Flags), ToggleId);
              ToggleBitfieldValue_t(world_edit_op_flags, BrushLayer->Settings.Flags, WorldEditOpFlag_Disabled);
            } break;


          }

          cs LayerName = GetBrushLayerUiText(&BrushLayer->Settings, TranArena);
          ui_render_params LayerNameParams = DefaultUiRenderParams_Button;
          if (LayerIndex == Editor->CurrentBrush_SelectedLayerIndex) { LayerNameParams.FStyle = &DefaultSelectedStyle; }
          /* if (IsEdited(UiChangeEvents, &BrushLayer->Settings.Disabled)) { LayerNameParams.FStyle = &DefaultEditedStyle; } */
          if (Button(Ui, FSz("%S", LayerName), ToggleId, &LayerNameParams))
          {
            Editor->CurrentBrush_SelectedLayerIndex = LayerIndex;
          }

          DoColorSwatch(Ui, V2(20), HSVtoRGB(BrushLayer->Settings.HSVColor));
          PushForceAdvance(Ui, V2(10,0));

          PushNewRow(Ui);
        }
        PushTableEnd(Ui);

        PushNewRow(Ui);
        PushColumn(Ui, CSz(" ----- DETAILS -----"));
        PushNewRow(Ui);
        PushNewRow(Ui);

        PushTableStart(Ui);
          OPEN_INDENT_FOR_TOGGLEABLE_REGION();
            {
              if (Editor->CurrentBrush_SelectedLayerIndex >= 0 &&
                  Editor->CurrentBrush_SelectedLayerIndex < BrushInstance.LayerCount)
              {
                auto BrushLayer = BrushInstance.Layers + Editor->CurrentBrush_SelectedLayerIndex;
                DoEditorUi(Ui, BrushSettingsWindow, BrushLayer, {}, ThisHash, &DefaultUiRenderParams_Button, UiChangeEvents, &ClickedFieldId);
              }
            }
          CLOSE_INDENT_FOR_TOGGLEABLE_REGION();
        PushTableEnd(Ui);

        /* IterateOver(UiChangeEvents, ChangeRecord, ChangeRecordIndex) */
        for (u32 ChangeRecordIndex = 0; ChangeRecordIndex < AtElements(UiChangeEvents).Index; /* no increment, we're removing elements */)
        {
          auto ChangeRecord = GetPtr(UiChangeEvents, ChangeRecordIndex);
          if (ChangeRecord->Flags & BasePtrRelativeEditFlag_Changed)
          {
            // NOTE(Jesse): The base_ptr_relative_edit comes in with the Value
            // field set to whatever the previous value was.  For Instance edits, we
            // actually want to record what the Current value is, so we do that swap here
            //
            // @semantics_of_primitive_value_changed_record::Value
            u64 BrushValue = GetCurrentValue(u64(Edit->Brush), ChangeRecord);
            ChangeRecord->Value = GetCurrentValue(u64(&BrushInstance), ChangeRecord);;

            // Remove change records that are resetting values to their original
            if (BrushValue == ChangeRecord->Value)
            {
              RemoveOrdered(UiChangeEvents, {ChangeRecordIndex});
            }
            else
            {
              ChangeRecordIndex++;
            }

            SetDirty(Edit, True);
          }
          else
          {
            ChangeRecordIndex++;
          }
        }

        // Handle right-click on edited fields to directly remove the edit
        if (Ui->Input->RMB.Clicked)
        {
          // Find and remove the change record for this field
          for (u32 ChangeRecordIndex = 0; ChangeRecordIndex < AtElements(UiChangeEvents).Index; /* no increment, we're removing elements */)
          {
            auto ChangeRecord = GetPtr(UiChangeEvents, ChangeRecordIndex);
            if (ChangeRecord->ClickedFieldId == ClickedFieldId)
            {
              Assert(IsValid(&ChangeRecord->ClickedFieldId));
              RemoveOrdered(UiChangeEvents, {ChangeRecordIndex});
              SetDirty(Edit, True);
              break;
            }
            else
            {
              ChangeRecordIndex++;
            }
          }
        }

      }

    }

  }
  else
  {
    PushColumn(Ui, CSz("No Edit Selected"));
  }

}

link_internal void
DoBrushDetailsWindow( engine_resources *Engine,
                      world_edit_brush *Brush,
                         window_layout *BrushSettingsWindow,
    base_ptr_relative_edit_block_array *UiChangeEvents )
{
  UNPACK_ENGINE_RESOURCES(Engine);

  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(u32(u64(BrushSettingsWindow)));

  Assert(Brush);
  {
    b32 IsNewBrush = False;
    {
      b32 BrushUninitialized = Brush->NameBuf[0] == 0 && Brush->LayerCount == 0;
      if (BrushUninitialized)
      {
        NewBrush(Brush);
        IsNewBrush = True;
      }
    }

    //
    // Brush toolbar buttons
    //
    {

      {
        u32 IconBits =
          (1 << UiEditorAction_New)  |
          (1 << UiEditorAction_Save) |
          (1 << UiEditorAction_Duplicate);

        ui_id BaseId = UiId(BrushSettingsWindow, Brush, 0, 0);

        ui_action_result BrushActionResult = DoEditorActionsButtons(Ui, BrushSettingsWindow, BaseId, IconBits);
        switch (BrushActionResult.Action)
        {
          case UiEditorAction_NoAction: {} break;

          case UiEditorAction_New:
          {
            world_edit_brush ThisBrush = NewBrush();
            Editor->CurrentBrush = Insert(ThisBrush, &Editor->LoadedBrushes, Editor->Memory);
          } break;

          case UiEditorAction_Save:
          {
            cs BrushFilepath = GetFilenameForBrush(CS(Brush->NameBuf));
            SaveBrush(Brush, BrushFilepath.Start);
          } break;

          case UiEditorAction_Duplicate:
          {
            world_edit_brush Duplicated = *Brush;

            cs_buffer Pieces = Split( CS(Duplicated.NameBuf), '.', GetTranArena());

            if (Pieces.Count > 2)
            {
              cs BrushNameString = Pieces.Start[0];
              cs VersionString   = Pieces.Start[Pieces.Count-2];

              s32 VersionNumber;
              if ( ParseInteger(VersionString, &VersionNumber) )
              {
                cs BrushFilepath = GetFilenameForBrush(BrushNameString, VersionNumber);
                while (FileExists(BrushFilepath.Start))
                {
                  ++VersionNumber;
                  BrushFilepath = GetFilenameForBrush(BrushNameString, VersionNumber);
                }

                SaveBrush(&Duplicated, BrushFilepath.Start);
              }
            }
            else
            {
              cs BrushFilepath = GetFilenameForBrush(CS(Duplicated.NameBuf), 1);
              SaveBrush(&Duplicated, BrushFilepath.Start);
            }

            Editor->CurrentBrush = Insert(Duplicated, &Editor->LoadedBrushes, Editor->Memory);
          } break;

          InvalidDefaultCase;
        }
      }

      {

        {
          PushNewRow(Ui);
          PushNewRow(Ui);
          PushTableStart(Ui);

          {
            ui_id TextBoxId = UiId(BrushSettingsWindow, "name_buf_textbox", Brush->NameBuf);
            cs NameBuf = CS(Brush->NameBuf);
            TextBox(Ui, CSz("BrushName"), NameBuf, NameBuf_Len, TextBoxId);
            PushNewRow(Ui);
          }

          {
            DoEditorUi(Ui, BrushSettingsWindow, &Brush->BrushBlendMode, CSz("Blend"), ThisHash, &DefaultUiRenderParams_Generic, UiChangeEvents);
            /* DoEditorUi(Ui, BrushSettingsWindow, &Brush->Smoothing,      CSz("Smoothing"), ThisHash, &DefaultUiRenderParams_Generic, UiChangeEvents); */
          }

          PushTableEnd(Ui);

          PushNewRow(Ui);
          PushColumn(Ui, FSz(" ----- LAYERS (%d/%d) ", Brush->LayerCount, MAX_BRUSH_LAYERS), &DefaultUiRenderParams_Generic);

          if (Button(Ui, &Ui->IconTextureArray, UiIconIndex_Add, UiId(BrushSettingsWindow, "brush layer add", Brush, 0)))
          {
            if (Brush->LayerCount < MAX_BRUSH_LAYERS)
            {
              Editor->CurrentBrush_SelectedLayerIndex = Brush->LayerCount++;
            }
            Editor->CurrentBrushDirty = True;
          }

          PushColumn(Ui, CSz(" -----"), &DefaultUiRenderParams_Generic);
          PushNewRow(Ui);
          PushNewRow(Ui);
        }

      }

      {
        s32 EditLayerIndex = 0;
        ui_editor_action BrushLayerAction = {};

        PushTableStart(Ui);

        brush_layer *BrushLayers = Brush->Layers;
        RangeIterator(LayerIndex, Brush->LayerCount)
        {
          brush_layer *BrushLayer = BrushLayers + LayerIndex;

          ui_id ToggleId = UiId(BrushSettingsWindow, "brush_layer toggle interaction", ThisHash, u32(LayerIndex));


          ui_id BaseId = UiId(BrushSettingsWindow, BrushLayer, 0, 0);

          u32 EyeIcon = (BrushLayer->Settings.Flags & WorldEditOpFlag_Disabled)?  (1<<UiEditorAction_Show) : (1<<UiEditorAction_Hide);
          u32 IconBits =
            EyeIcon |
            (1 << UiEditorAction_ReorderUp)   |
            (1 << UiEditorAction_ReorderDown) |
            (1 << UiEditorAction_Duplicate)   ;

          ui_action_result BrushActionResult = DoEditorActionsButtons(Ui, BrushSettingsWindow, BaseId, IconBits);

          switch (BrushActionResult.Action)
          {
            InvalidDefaultCase;

            case UiEditorAction_NoAction: break;

            case UiEditorAction_Show:
            case UiEditorAction_Hide:
            {
              ToggleBitfieldValue_t(world_edit_op_flags, BrushLayer->Settings.Flags, WorldEditOpFlag_Disabled);
              Editor->CurrentBrushDirty = True;
            } break;


            case UiEditorAction_ReorderDown:
            case UiEditorAction_Duplicate:
            case UiEditorAction_ReorderUp:
            {
              BrushLayerAction = BrushActionResult.Action;
              EditLayerIndex = LayerIndex;
              Editor->CurrentBrushDirty = True;
            } break;
          }

          cs LayerName = GetBrushLayerUiText(&BrushLayer->Settings, GetTranArena());
          ui_render_params LayerNameParams = DefaultUiRenderParams_Button;
          if (LayerIndex == Editor->CurrentBrush_SelectedLayerIndex) { LayerNameParams.FStyle = &DefaultSelectedStyle; }
          if (Button(Ui, FSz("%S", LayerName), ToggleId, &LayerNameParams))
          {
            Editor->CurrentBrush_SelectedLayerIndex = LayerIndex;
          }

          DoColorSwatch(Ui, V2(20), HSVtoRGB(BrushLayer->Settings.HSVColor));
          PushForceAdvance(Ui, V2(10,0));

          auto ButtonId = UiId(BrushSettingsWindow, "brush_layer delete", ThisHash, u32(LayerIndex));
          if (Button(Ui, &Ui->IconTextureArray, UiIconIndex_Trash, ButtonId))
          {
            BrushLayerAction = UiEditorAction_Delete;
            EditLayerIndex = LayerIndex;
            Editor->CurrentBrushDirty = True;
          }

          if (IsNewBrush && LayerIndex == 0)
          {
            SetToggleButton(Ui, ToggleId, True);
          }

          PushNewRow(Ui);
        }
        PushTableEnd(Ui);

        PushNewRow(Ui);
        PushColumn(Ui, CSz(" ----- DETAILS -----"));
        PushNewRow(Ui);
        PushNewRow(Ui);


        PushTableStart(Ui);
          OPEN_INDENT_FOR_TOGGLEABLE_REGION();
            {
              if (Editor->CurrentBrush_SelectedLayerIndex >= 0 &&
                  Editor->CurrentBrush_SelectedLayerIndex <= Editor->CurrentBrush->LayerCount)
              {
                auto BrushLayer = Editor->CurrentBrush->Layers + Editor->CurrentBrush_SelectedLayerIndex;
                DoEditorUi(Ui, BrushSettingsWindow, BrushLayer, {}, ThisHash, &DefaultUiRenderParams_Button, UiChangeEvents);
              }
            }
          CLOSE_INDENT_FOR_TOGGLEABLE_REGION();
        PushTableEnd(Ui);

        if (BrushLayerAction == UiEditorAction_ReorderUp)
        {
          if (EditLayerIndex > 0)
          {
            brush_layer *BrushLayer = BrushLayers + EditLayerIndex;
            brush_layer Tmp = BrushLayers[EditLayerIndex-1];
            BrushLayers[EditLayerIndex-1].Settings = BrushLayer->Settings;
            BrushLayer->Settings = Tmp.Settings;
          }
        }

        if (BrushLayerAction == UiEditorAction_ReorderDown)
        {
          if (Brush->LayerCount)
          {
            if (EditLayerIndex < Brush->LayerCount-1)
            {
              brush_layer *BrushLayer = BrushLayers + EditLayerIndex;
              brush_layer Tmp = BrushLayers[EditLayerIndex+1];
              BrushLayers[EditLayerIndex+1].Settings = BrushLayer->Settings;
              BrushLayer->Settings = Tmp.Settings;
            }
          }
        }

        if (BrushLayerAction == UiEditorAction_Duplicate)
        {
          if (Brush->LayerCount < MAX_BRUSH_LAYERS)
          {
            Brush->LayerCount += 1;

            // Shuffle layers forward.  This conveniently duplicates the EditLayerIndex
            RangeIteratorReverseRange(LayerIndex, MAX_BRUSH_LAYERS, EditLayerIndex+1)
            {
              BrushLayers[LayerIndex].Settings = BrushLayers[LayerIndex-1].Settings;
            }
            Editor->CurrentBrush_SelectedLayerIndex = EditLayerIndex+1;
          }
        }

        if (BrushLayerAction == UiEditorAction_Delete)
        {
          // NOTE(Jesse): Not an `if` because we shouldn't be able to ask to
          // delete a layer if there aren't any to delete!
          Assert(Brush->LayerCount > 0);

          // Shuffle layers backwards, overwriting EditLayerIndex
          RangeIteratorRange(LayerIndex, MAX_BRUSH_LAYERS, EditLayerIndex+1)
          {
            Assert(LayerIndex >= 0 && LayerIndex < MAX_BRUSH_LAYERS);
            BrushLayers[LayerIndex-1].Settings = BrushLayers[LayerIndex].Settings;
          }

          Brush->LayerCount -= 1;
        }
      }
    }

  }
}

link_internal aabb
GetSelectedEditBounds(world *World, level_editor *Editor)
{
  aabb Result = InvertedInfinityRectangle_rect3();
  IterateOver(&Editor->SelectedEditIndices, EditIndex, EditIndexIndex)
  {
    world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
    aabb EditAABB = GetSimSpaceRect(World, Edit->Region);
    Result = Union(&Result, &EditAABB);
  }
  return Result;
}

link_internal void
UpdateSelectionRegionFromSelectedEdits(world *World, level_editor *Editor)
{
  if (Count(&Editor->SelectedEditIndices))
  {
    aabb TotalEditAreas = GetSelectedEditBounds(World, Editor);
    Editor->Selection.Region = SimSpaceToCanonical(World, &TotalEditAreas);
  }
  else
  {
    Editor->Selection.ModMode = SelectionModificationMode_None;
  }
}

link_internal aabb_intersect_result
EditWorldSelection(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  Assert( Editor->SelectedTool == UiEditorTool_Brush );

  auto PrevRegion = Editor->Selection.Region;

  aabb_intersect_result WorldEditsAABB = {};

  Editor->Selection.InitialSelect = False;
  Editor->Selection.Diff          = {};

  UpdateSelectionRegionFromSelectedEdits(World, Editor);

  switch (Editor->Selection.ModMode)
  {
    case SelectionModificationMode_None:
    {
      Assert(Count(&Editor->SelectedEditIndices) == 0);
    } break;

    case SelectionModificationMode_Initialize:
    {
      Assert(SelectionIncomplete(Editor->Selection.Clicks));
      Assert(Count(&Editor->SelectedEditIndices) == 1);

      // Hot update selection region before we click the second point
      // Must come first or we get a frame of lag.
      //
      if (Engine->MousedOverVoxel.Tag)
      {
        auto MouseP = Canonical_Position(&Engine->MousedOverVoxel.Value);
        MouseP.Offset = Floor(MouseP.Offset);

        cp MinP = Min(Editor->Selection.Base, MouseP);
        cp MaxP = Max(Editor->Selection.Base, MouseP) + V3(1.f);
        /* Assert(MinP <= MaxP); */
        Editor->Selection.Region = RectMinMax(MinP, MaxP);
      }

      // Update Clicks and initial position
      //
      if (Hotkeys->Primary->Clicked) // Now asserted -- '&& Editor->SelectedTool == UiEditorTool_Brush)'
      {
        switch (Editor->Selection.Clicks)
        {
          case 0:
          {
            if (Engine->MousedOverVoxel.Tag)
            {
              Editor->Selection.Clicks += 1;
              auto MouseP = Canonical_Position(&Engine->MousedOverVoxel.Value);
              MouseP.Offset = Floor(MouseP.Offset);
              Editor->Selection.Base = MouseP;
            }
          } break;

          case 1:
          {
            Editor->Selection.Clicks += 1;
            Editor->Selection.InitialSelect = True;
            Editor->Selection.ModMode = SelectionModificationMode_Modify;
          } break;

          InvalidDefaultCase;
        }
      }
    } break;

    case SelectionModificationMode_Modify:
    {
      Assert(SelectionComplete(Editor->Selection.Clicks));
      Assert(Count(&Editor->SelectedEditIndices) > 0);
      // Edit the selection region
      //
      rect3i ModifiedSelection = {};
      {
        // If we're hovering a face and click, set ClickedFace, which is the
        // source of truth that signals we're editing the selection region
        //
        if (Engine->MaybeMouseRay.Tag == Maybe_Yes)
        {
          ray Ray = Engine->MaybeMouseRay.Ray;

          aabb SelectionAABB = GetSimSpaceRect(World, Editor->Selection.Region);
          WorldEditsAABB = Intersect(&SelectionAABB, &Ray);
          face_index Face = WorldEditsAABB.Face;
          if (Face)
          {
            b32 ModInProgress = ChordPressed(&Hotkeys->ResizeSelection_AllAxies)         ||
                                ChordPressed(&Hotkeys->ResizeSelection_BothLinearAxies)  ||
                                ChordPressed(&Hotkeys->ResizeSelection_SingleLinearAxis) ||
                                ChordPressed(&Hotkeys->TranslateSelection_Linear)        ||
                                ChordPressed(&Hotkeys->TranslateSelection_Planar);

            if ( Hotkeys->Primary->Clicked && ModInProgress )
            {
              v3 PlaneBaseP = Ray.Origin + (WorldEditsAABB.t*Ray.Dir);
              Editor->Selection.ModState.ClickedFace = Face;
              Editor->Selection.ModState.ClickedP[0] = PlaneBaseP;
            }
          }

          // If we're editing the selection region, Compute the proposed modification
          // and make it permanent when we release the LMB
          //
          if (Editor->Selection.ModState.ClickedFace)
          {
            world_edit_selection_mode SelectionMode = ComputeSelectionMode(Hotkeys);
            if (SelectionMode) // We could have started a selection edit and released the accelerator key
            {
              UpdateSelectionStateForFrame( &Ray, Camera, Hotkeys, SelectionMode, &Editor->Selection.ModState );
              v3 UpdateVector = {};
              ModifiedSelection = DoSelectonModification(Engine, &Ray, SelectionMode, &Editor->Selection.ModState, SelectionAABB, &UpdateVector);
              if (Hotkeys->Primary->Pressed == False)
              {
                // If we actually changed the selection region
                rect3cp ProposedSelection = SimSpaceToCanonical(World, &ModifiedSelection);

                // Make ModifiedSelection permanent
                Editor->Selection.Region = ProposedSelection;
                Editor->Selection.Diff   = UpdateVector;
              }

              // Draw proposed modification region
              //
              rect3 ModifiedAABB = Rect3(&ModifiedSelection);
              v3 CameraSimP = GetSimSpaceP(World, Camera->CurrentP);
              r32 BaseThicc = GetSelectionThicknessForDistance( Distance(CameraSimP, GetCenter(&ModifiedAABB)) );
              DEBUG_DrawSimSpaceAABB(Engine, &ModifiedAABB, RGB_GREEN, BaseThicc*0.75f);
            }
          }
        }

      }
    } break;
  }

  if (Editor->Selection.InitialSelect) { Info("InitialSelect"); }

  return WorldEditsAABB;
}

link_internal cp
GetSelectionCenterP(world *World, level_editor *Editor)
{
  v3i Dim = GetSelectionDim(World, Editor);
  cp Result = Canonicalize(World, Editor->Selection.Region.Min + V3(Dim/2));
  return Result;
}

link_internal v3 
ColorIndexToV3(u16 ColorIndex)
{
  u32 FiveBits = 0b0000000000011111;
  u32 SixBits  = 0b0000000000111111;

  f32 R = f32((ColorIndex >> 11) & FiveBits) / f32(FiveBits);
  f32 G = f32((ColorIndex >> 6)  & FiveBits) / f32(FiveBits);
  f32 B = f32((ColorIndex >> 0)  & SixBits) / f32(SixBits);

  v3 Result = V3(R,G,B);
  return Result;
}


link_internal void
DoColorPickerSection(  renderer_2d *Ui,
                     window_layout *Window, 
                               u32  ThisHash,
                                v3 *HSVDest,
                               u32  HSVElementIndex,
                               u32  Slices,
                                v2  WidgetDim,
                               f32  Curve,
base_ptr_relative_edit_block_array *UiChangeEvents = 0)
{
  v2 QuadDim = V2(WidgetDim.x/r32(Slices), WidgetDim.y);
  v4 Padding = V4(0);
  v3 HSV = *HSVDest;

  r32 CurrentValue = HSVDest->E[HSVElementIndex];

  ui_element_reference SaturationTable = PushTableStart(Ui);
  RangeIterator_t(u8, ColorIndex, Slices)
  {
    r32 Value = r32(ColorIndex)/r32(Slices-1);
    Value = Powf(Value, Curve);

    HSV.E[HSVElementIndex] = Value;
    v3 RGB = HSVtoRGB(HSV);

    b32 Selected = Value == CurrentValue;
    ui_style Style = FlatUiStyle(RGB);
    ui_id Id = UiId( Window, "ColorPicker value button", u32(u64(HSVDest)), ThisHash ^ u32(u64(Cast(void*, u64(ColorIndex) | u64(HSVElementIndex<<16)))) );

    interactable_handle ColorPickerButton = PushButtonStart(Ui, Id);
      PushUntexturedQuad(Ui, {}, QuadDim, zDepth_Text, &Style, Padding );
    PushButtonEnd(Ui);

    b32 ButtonHover = Hover(Ui, &ColorPickerButton);
    if (Selected || ButtonHover)
    {
      f32 BorderDim = 1.f;
       v3 BorderColor = V3(1.0f);
      PushRelativeBorder(Ui, V2(-1.f,1.f)*QuadDim, BorderColor, V4(BorderDim));
    }

    if (ButtonHover)
    {
      PushTooltip(Ui, FSz("%d %.2V3", ColorIndex, &RGB));
    }

    if (Clicked(Ui, &ColorPickerButton))
    {
      HSVDest->E[HSVElementIndex] = Value;
      MaybePushChangeRecord( UiChangeEvents, HSVDest->E+HSVElementIndex, Id);
    }
  }
  PushTableEnd(Ui);
  PushNewRow(Ui);
}

link_internal void
DoColorPicker(renderer_2d *Ui, window_layout *Window, v3 *HSVDest, b32 ShowColorSwatch, u32 ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents /* = 0 */)
{
  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(ParentHash ^ u32(u64(HSVDest)));

  u8 FourBits    = 0b1111;
  u8 FiveBits    = 0b11111;
  u8 SixBits     = 0b111111;
  u8 SevenBits   = 0b1111111;

  u16 HueSlices        = SixBits;
  u16 SaturationSlices = FiveBits;
  u16 ValueSlices      = FiveBits;

  v2 ColorPickerSectionDim = V2(256, 30);

  PushTableStart(Ui);

  /* DoColorPickerSection(Ui, Window, ThisHash, HSVDest, 0, HueSlices,        ColorPickerSectionDim, 1.f,   UiChangeEvents); */
  /* DoColorPickerSection(Ui, Window, ThisHash, HSVDest, 1, SaturationSlices, ColorPickerSectionDim, 1.f, UiChangeEvents); */
  /* DoColorPickerSection(Ui, Window, ThisHash, HSVDest, 2, ValueSlices,      ColorPickerSectionDim, 1.f , UiChangeEvents); */

  DoColorPickerSection(Ui, Window, ThisHash, HSVDest, 0, HueSlices,        ColorPickerSectionDim, 1.f,   UiChangeEvents);
  DoColorPickerSection(Ui, Window, ThisHash, HSVDest, 1, SaturationSlices, ColorPickerSectionDim, 0.30f, UiChangeEvents);
  DoColorPickerSection(Ui, Window, ThisHash, HSVDest, 2, ValueSlices,      ColorPickerSectionDim, 0.9f , UiChangeEvents);

  PushTableEnd(Ui);
  PushNewRow(Ui);

  v3 RGB = HSVtoRGB(*HSVDest);
  if (ShowColorSwatch)
  {
    v2 QuadDim = V2(ColorPickerSectionDim.x, ColorPickerSectionDim.x);
    DoColorSwatch(Ui, QuadDim, RGB);
    PushNewRow(Ui);
  }

  cs HSVColorString = FSz("HSV (%.2V3)", HSVDest);
  cs RGBColorString = FSz("RGB (%.2V3)", &RGB);

  ui_render_params ReadoutParams = DefaultUiRenderParams_Column;
  if (IsEdited(UiChangeEvents, HSVDest, sizeof(*HSVDest))) { ReadoutParams.FStyle = &DefaultEditedStyle; }

  PushColumn(Ui, HSVColorString, &ReadoutParams);
  PushNewRow(Ui);

  PushColumn(Ui, RGBColorString, &ReadoutParams);
}

link_internal void
DoColorPickerToggle(renderer_2d *Ui, window_layout *Window, v3 *HSVDest, b32 ShowColorSwatch, u32 ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents /* = 0 */ )
{
  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(ParentHash ^ u32(u64(HSVDest)));

  ui_id InteractionId = UiId(Window, "ColorPicker toggle button", HSVDest, ThisHash);

  ui_render_params LabelParams = DefaultUiRenderParams_Column;
  b32 Edited = IsEdited(UiChangeEvents, HSVDest, sizeof(*HSVDest));
  if (Edited) { LabelParams.FStyle = &DefaultEditedStyle; }

  if (ToggledOn(Ui, InteractionId))
  {
    PushColumn(Ui, CSz("Color"), &LabelParams);
    // NOTE(Jesse): Gotta use a discrete button id for this
    PushNewRow(Ui);

    DoColorPicker(Ui, Window, HSVDest, ShowColorSwatch, ParentHash, UiChangeEvents);

    if (Button(Ui, CSz("Done"), UiId(Window, "ColorPicker toggle close", HSVDest, ThisHash)))
    { SetToggleButton(Ui, InteractionId, False); }
  }
  else
  {
    PushColumn(Ui, CSz("Color"), &LabelParams);
    ui_style BStyle = UiStyleFromLightestColor(HSVtoRGB(*HSVDest));
    u32 StartIndex = StartColumn(Ui);
      ToggleButtonStart(Ui, InteractionId, &BStyle); //, Padding, AlignFlags);
        v2 Dim = V2(25);
        PushUntexturedQuad(Ui, V2(0), Dim, zDepth_Text, &BStyle);
      ToggleButtonEnd(Ui);
    EndColumn(Ui, StartIndex);
  }

  PushNewRow(Ui);
}

#if 0
link_internal b32
CheckSettingsChanged(world_edit_brush *Brush)
{
  b32 Result = False;
  RangeIterator(LayerIndex, Brush->LayerCount)
  {
    brush_layer *Layer = Brush->Layers + LayerIndex;
    Result |= !AreEqual(&Layer->Settings, &Layer->PrevSettings);
    Layer->PrevSettings = Layer->Settings;
  }
  return Result;
}

link_internal b32
CheckSettingsChanged(world_edit *Edit)
{
  b32 Result = False;
  if (Edit->Brush)
  {
    Result = CheckSettingsChanged(Edit->Brush);
  }
  return Result;
}
#endif

link_internal rect3cp
GetWorldEditGatherBounds(world *World, world_edit *Edit, rect3cp Region)
{
  aabb Bounds = GetSimSpaceRect(World, Region);
  if (Edit->Brush)
  {
    world_edit_brush BrushInstance = *Edit->Brush;
    ApplyInstanceEdits(&BrushInstance, &Edit->InstanceEdits);

    RangeIterator(LayerIndex, BrushInstance.LayerCount)
    {
      brush_layer *Layer = BrushInstance.Layers + LayerIndex;
      if (IsLayerHidden(Layer)) { continue; }
      aabb LayerBounds = ComputeEditBoundsFromLayerTransforms(Layer, Region, Edit->Rotation, World->Center);
      Bounds = Union(&Bounds, &LayerBounds);
    }
  }
  return SimSpaceToCanonical(World, &Bounds);
}

link_internal void
GatherOctreeNodesContainingEdit(octree_node *Node, world_edit *Edit, octree_node_ptr_block_array *Result)
{
  auto EditIndex = Find(&Node->Edits, Edit);
  if (IsValid(&EditIndex))
  {
    Push(Result, Node);
    if (Node->Type == OctreeNodeType_Branch)
    {
      RangeIterator(Index, s32(ArrayCount(Node->Children)))
      {
        GatherOctreeNodesContainingEdit(Node->Children[Index], Edit, Result);
      }
    }
  }
}

link_internal void
ApplyEditToOctree(engine_resources *Engine, world_edit *Edit, memory_arena *TempMemory)
{
  UNPACK_ENGINE_RESOURCES(Engine);
  Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

  Info("Applying Edit(%p) to Octree", Edit);

  // Gather newly overlapping nodes and add the edit

  {
    octree_node_ptr_block_array Nodes = OctreeNodePtrBlockArray(TempMemory);

    rect3cp QueryRegion = GetWorldEditGatherBounds(World, Edit, Edit->Region);


    // NOTE(Jesse):This doesn't fix the problem I think it should ..when we erase
    // blocks right on the border of a chunk we get a hole.  I claim this should
    // fix it, but for some reason it doesnt..
#if 0
    {
      QueryRegion.Min.Offset -= 1.f;
      QueryRegion.Max.Offset += 1.f;
      Canonicalize(World, &QueryRegion.Min);
      Canonicalize(World, &QueryRegion.Max);
    }
#endif

    GatherOctreeNodesOverlapping_Recursive(World, &World->Root, &QueryRegion, &Nodes);

    IterateOver(&Nodes, Node, NodeIndex)
    {
      // @duplicate_node_edit_append_code
      AcquireFutex(&Node->Lock);

      {
        // Shouldn't have this edit already attached ..
        world_edit_ptr_block_array_index Index = Find(&Node->Edits, Edit);
        Assert( IsValid(&Index) == False );
      }

      if (Node->Edits.Memory == 0)
      {
        Node->Edits = WorldEditPtrBlockArray(Editor->Memory);
      }

      Push(&Node->Edits, Edit);

      Node->Dirty = True;
      ReleaseFutex(&Node->Lock);
    }
  }
}

link_internal void
MarkOctreeNodesContainingEditDirty(engine_resources *Engine, world_edit *Edit, memory_arena *TempMemory)
{
  UNPACK_ENGINE_RESOURCES(Engine);
  Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

  {
    octree_node_ptr_block_array Nodes = OctreeNodePtrBlockArray(TempMemory);

    GatherOctreeNodesContainingEdit(&World->Root, Edit, &Nodes);

    IterateOver(&Nodes, Node, NodeIndex)
    {
      {
        world_edit_ptr_block_array_index Index = Find(&Node->Edits, Edit);
        Assert( IsValid(&Index) == True );
      }

      Node->Dirty = True;
    }
  }
}

#if BONSAI_INTERNAL
link_internal void
SanityCheckOctreeDoesNotContainEdit_Recursive(world *World, octree_node *Current, world_edit *Edit)
{
  Assert(Current);

  IterateOver(&Current->Edits, TestEdit, EditIndex)
  {
    Assert(Edit != TestEdit);
  }

  switch(Current->Type)
  {
    InvalidCase(OctreeNodeType_Undefined);

    case OctreeNodeType_Leaf:
    {
    } break;

    case OctreeNodeType_Branch:
    {
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[0], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[1], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[2], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[3], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[4], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[5], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[6], Edit);
      SanityCheckOctreeDoesNotContainEdit_Recursive(World, Current->Children[7], Edit);
    } break;
  }
}
#endif

link_internal void
DropEditFromOctree(engine_resources *Engine, world_edit *Edit, memory_arena *TempMemory)
{
  UNPACK_ENGINE_RESOURCES(Engine);
  Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

  octree_node_ptr_block_array Nodes = OctreeNodePtrBlockArray(TempMemory);

  GatherOctreeNodesContainingEdit(&World->Root, Edit, &Nodes);


  IterateOver(&Nodes, Node, NodeIndex)
  {
    // @duplicate_node_edit_drop_code
    AcquireFutex(&Node->Lock);
    auto Index = Find(&Node->Edits, Edit);
    Assert(IsValid(&Index)); // There shouldn't be a node that doesn't contain the edit
    RemoveUnordered(&Node->Edits, Index);

    // Need to reinitialize chunks that no longer have the edit so that it
    // doesn't stay intact in chunks that lose it entirely
    Node->Dirty = True;
    ReleaseFutex(&Node->Lock);
  }

#if BONSAI_INTERNAL
  SanityCheckOctreeDoesNotContainEdit_Recursive(World, &World->Root, Edit);
#endif
}

//
// TODO(Jesse): We could check if world chunk positions of GetBoundingBox(Edit)
// and UpdateBounds are equal, then just mark all the chunks dirty.  Not doing
// this for now because this is probably fast enough, but if I ever try to
// optimize this function, that'd be a good place to start.
//
link_internal void
UpdateWorldEditBounds(engine_resources *Engine, world_edit *Edit, rect3cp UpdatedBounds, memory_arena *TempMemory)
{
  Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

  octree_node_ptr_block_array OldNodes = OctreeNodePtrBlockArray(TempMemory);
  octree_node_ptr_block_array UpdatedNodes = OctreeNodePtrBlockArray(TempMemory);

  auto World = Engine->World;

  GatherOctreeNodesContainingEdit(&World->Root, Edit, &OldNodes);
  rect3cp UpdatedGatherBounds = GetWorldEditGatherBounds(World, Edit, UpdatedBounds);
  GatherOctreeNodesOverlapping_Recursive(World, &World->Root, &UpdatedGatherBounds, &UpdatedNodes);


  {
    IterateOver(&OldNodes, Node, NodeIndex)
    {
      rect3cp NodeBounds = GetBoundingBox(World, Node);
      if (Intersect(World, &NodeBounds, &UpdatedGatherBounds) == False)
      {
        // @duplicate_node_edit_drop_code
        AcquireFutex(&Node->Lock);
        auto Index = Find(&Node->Edits, Edit);
        Assert(IsValid(&Index)); // There shouldn't be a node that doesn't contain the edit
        RemoveUnordered(&Node->Edits, Index);

        // Need to reinitialize chunks that no longer have the edit so that it
        // doesn't stay intact in chunks that lose it entirely
        ReleaseFutex(&Node->Lock);
      }
      Node->Dirty = True;
    }
  }

  {
    IterateOver(&UpdatedNodes, Node, NodeIndex)
    {
      AcquireFutex(&Node->Lock);
      auto Index = Find(&Node->Edits, Edit);
      if (IsValid(&Index) == False)
      {
        // @duplicate_node_edit_append_code
        if (Node->Edits.Memory == 0)
        {
          Node->Edits = WorldEditPtrBlockArray(Engine->Editor.Memory);
        }

        Push(&Node->Edits, Edit);
      }
      Node->Dirty = True;
      ReleaseFutex(&Node->Lock);
    }
  }

  Edit->Region = UpdatedBounds;
}

link_internal void
ReapplyEditToOctree(engine_resources *Engine, world_edit *Edit, memory_arena *TempMemory)
{
  // TODO(Jesse): Is there a better way to do this, or do we even care?
  UpdateWorldEditBounds(Engine, Edit, Edit->Region, TempMemory);
  /* MarkOctreeNodesContainingEditDirty(Engine, Edit, TempMemory); */
}

link_internal void
ReapplyEditsUsingBrush(engine_resources *Engine, world_edit_brush *Brush)
{
  NotImplemented;
  // TODO(Jesse): Is there a better way to do this, or do we even care?
  /* UpdateWorldEditBounds(Engine, Edit, Edit->Region, TempMemory); */
}

#if 0
// TODO(Jesse): wtf?
link_internal b32
AnyValidLayersRemaining(world_edit_brush *Brush, s32 At)
{
  b32 HasValidLayer = False;
  RangeIteratorRange(LayerIndex, Brush->LayerCount, At)
  {
    brush_layer *Layer = &Brush->Layers[LayerIndex];
    if (Layer->Settings.Disabled) continue;

    switch (Layer->Settings.Type)
    {
      case BrushLayerType_Brush:
      {
        if (Layer->Settings.Brush) { HasValidLayer = True; }
      } break;

      case BrushLayerType_Noise:
      case BrushLayerType_Shape:
      {
        HasValidLayer = True;
      } break;
    }
  }
  return HasValidLayer;
}
#endif

#if 0

link_internal void
IncrementAllEditOrdinalsAbove(world_edit_block_array *Edits, u32 Ordinal)
{
  IterateOver(Edits, Edit, EditIndex)
  {
    if (Edit->Ordinal >= Ordinal)
    {
      if (Edit->Ordinal == EDIT_ORDINAL_TOMBSTONE) { continue; }
      ++Edit->Ordinal;
    }
  }
}


// NOTE(Jesse): @duplicated_edit_ordinal_sort_code
link_internal sort_key_buffer
GetEditsSortedByOrdianl(world_edit_block_array *Edits, memory_arena *TempMem)
{
  umm EditCount = TotalElements(Edits);
  sort_key *Keys = Allocate(sort_key, TempMem, EditCount);

  IterateOver(Edits, Edit, EditIndex)
  {
    u32 KeyIndex = u32(GetIndex(&EditIndex));
    Keys[KeyIndex] = {u64(Edit), u64(Edit->Ordinal)};
  }

  BubbleSort_descending(Keys, u32(EditCount));

  return {EditCount, Keys};
}
#endif


link_internal void
ApplyDiffToEditBuffer(engine_resources *Engine, v3 Diff, world_edit_block_array_index_block_array *Edits, world_edit_selection_mode SelectionMode)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  IterateOver(Edits, EditI, EditII)
  {
    world_edit *Edit = GetPtr(&Editor->Edits, *EditI);

    Assert(Engine->MaybeMouseRay.Tag == Maybe_Yes);
    ray *Ray = &Engine->MaybeMouseRay.Ray;
    aabb SelectionAABB = GetSimSpaceAABB(World, &Edit->Region);
    rect3i ModifiedSelection = DoSelectonModification(Engine, Ray, SelectionMode, &Editor->Selection.ModState, SelectionAABB);

    rect3cp NewRegion = SimSpaceToCanonical(World, &ModifiedSelection);
    UpdateWorldEditBounds(Engine, Edit, NewRegion, GetTranArena());
  }
}

link_internal void
DeleteEdit(engine_resources *Engine, world_edit *Edit, world_edit_block_array_index *EditIndex, world_edit_layer *Layer = 0)
{
  Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

  level_editor *Editor = &Engine->Editor;

  DropEditFromOctree(Engine, Edit, GetTranArena());

  if (Editor->HotEdit == Edit)
  {
    Editor->HotEdit = 0;
    Editor->HotEditIndex = {INVALID_BLOCK_ARRAY_INDEX};
  }
  if (Editor->EditInstanceDetailsIndex.Index == EditIndex->Index)
  {
    Editor->EditInstanceDetailsIndex = {INVALID_BLOCK_ARRAY_INDEX};
  }

  umm SelIndex = IndexOfValue(&Editor->SelectedEditIndices, EditIndex).Index;
  if (SelIndex != INVALID_BLOCK_ARRAY_INDEX)
  {
    RemoveUnordered(&Editor->SelectedEditIndices, {SelIndex});
  }

  if (Layer)
  {
    RemoveOrdered(&Layer->EditIndices, EditIndex);
  }

#if 0
  // TODO(Jesse): At the moment we just leak all the edit memory because it's
  // going to amount to so little, even if the user does tens of thousands
  // of edits.  We never serialize these, so it's really not a problem.  We
  // should clean these up, but I'd like to do a systemic way of reclaiming
  // blocks of memory like this, or maybe just make a switchy thing that can
  // use a heap allocator as the backing store instead..
  //
  if (AtElements(Edit->InstanceEdits))
  {
    FreeBlocks(Edit->InstanceEdits, Editor->EditBlockFreelist);
  }
#endif

  *Edit = {};
  SetBitfield(u32, Edit->Flags, WorldEditFlag_Tombstone);
}

link_internal void
DeleteSelectedEdits(engine_resources *Engine)
{
  level_editor *Editor = &Engine->Editor;
  IterateOver(&Editor->Layers, Layer, LayerIndex)
  {
    for (umm Index = Count(&Layer->EditIndices); Index > 0; --Index)
    {
      auto EditIndex = GetPtr(&Layer->EditIndices, Index-1);
      world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
      if (IsSelected(Edit))
      {
        DeleteEdit(Engine, Edit, EditIndex, Layer);
      }
    }
  }
  Assert(Count(&Editor->SelectedEditIndices) == 0);
  ResetSelection(Editor);
}

link_internal world_edit *
GetClosestEditIntersectingRay(level_editor *Editor, world *World, world_edit_block_array *Edits, ray *Ray, world_edit_block_array_index *ResultIndex = 0)
{
  world_edit *Result = {};
  world_edit_block_array_index Index = {INVALID_BLOCK_ARRAY_INDEX};

  r32 tMin = f32_MAX;
  IterateOver(&Editor->Layers, Layer, LayerIndex)
  {
    if (IsHidden(Layer) || IsCollapsed(Layer)) { continue; }

    IterateOver(&Layer->EditIndices, EditIndex, EII)
    {
      auto Edit = GetPtr(&Editor->Edits, *EditIndex);
      if (IsHidden(Edit)) { continue; }

      aabb Box = GetSimSpaceAABB(World, Edit->Region);
      aabb_intersect_result I = Intersect(Box, Ray);
      if (I.t < tMin)
      {
        tMin = I.t;
        Result = Edit;
        Index = *EditIndex;
      }
    }
  }

  if (ResultIndex)
    *ResultIndex = Index;

  return Result;
}

link_internal void
SpawnBrushInstance(engine_resources *Engine, world_edit_layer *Layer, world_edit_brush *Brush_in, rect3cp Region, v3 Rotation)
{
  UNPACK_ENGINE_RESOURCES(Engine);
  world_edit_brush *Brush = Upsert(*Brush_in, &Editor->LoadedBrushes, Editor->Memory);

  world_edit *Edit = NewEdit(Editor, Layer);

  Edit->Rotation = Rotation;
  Edit->Brush = Brush;
  Edit->Region = Region;

  Canonicalize(World, &Region.Max);
  Canonicalize(World, &Region.Max);

  ApplyEditToOctree(Engine, Edit, GetTranArena());
}

link_internal void
SpawnPrefabInstance(engine_resources *Engine, prefab *Prefab, cp SpawnPoint, world_edit_layer *Layer = 0)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  if (Layer == 0)
  {
    Layer = NewLayer(Editor);
  }

  cp MinP = { V3(f32_MAX), V3i(s32_MAX) };
  cp MaxP = { V3(f32_MIN), V3i(s32_MIN) };
  {
    IterateOver(&Prefab->Edits, PrefabEdit, StoredEditIndex)
    {
      MinP = Min(MinP, PrefabEdit->Region.Min);
      MaxP = Max(MaxP, PrefabEdit->Region.Max);
    }
  }

  IterateOver(&Prefab->Edits, PrefabEdit, StoredEditIndex)
  {

#if 1
    /* world_edit_brush *B = Upsert(*PrefabEdit->Brush, &Editor->LoadedBrushes, Editor->Memory); */
    /* world_edit *FinalEdit = NewEdit(Editor, Layer); */

    /* FinalEdit->Rotation = PrefabEdit->Rotation; */
    /* FinalEdit->Brush = B; */

    cp RelativeOffset = PrefabEdit->Region.Min - MinP;
    cp Dim = GetDim_cp(World, PrefabEdit->Region);

    rect3cp Region = {};
    Region.Min = SpawnPoint + RelativeOffset;
    Region.Max = SpawnPoint + RelativeOffset + Dim;

    SpawnBrushInstance(Engine, Layer, PrefabEdit->Brush, Region, PrefabEdit->Rotation);
    /* ApplyEditToOctree(Engine, FinalEdit, GetTranArena()); */
#else
#endif
  }

  DispatchPrefabSpawnCallback(Prefab->SpawnCallback, Prefab, SpawnPoint, RectMinMax(MinP, MaxP));
}

link_internal b32
FilterFilenamesByLoadableAssetExtensions(file_traversal_node *Node)
{
  b32 Result  = EndsWith(Node->Name, CSz(".vox"));
      Result |= EndsWith(Node->Name, CSz(".bmp"));
      Result |= EndsWith(Node->Name, CSz(".chunk"));
  return Result;
}

link_internal asset_thumbnail*
AllocateAssetThumbnail(platform *Plat, asset_thumbnail_block_array *AssetThumbnails)
{
  v2i ThumbnailDim = V2i(256);
  asset_thumbnail *Thumb = Push(AssetThumbnails);

  MakeTexture_RGBA_Async(&Plat->LoRenderQ, &Thumb->Texture, ThumbnailDim, (u32*)0, CSz("Thumbnail"));
  StandardCamera(&Thumb->Camera, 10000.0f, 100.0f, 0.f);

  return Thumb;
}

link_internal interactable_handle
RenderMeshPreviewToTextureAndInteractWithThumb( engine_resources *Engine,
                                                   window_layout *Window,
                                                 asset_thumbnail *Thumb,
                                             gpu_heap_allocation *Mesh,
                                                              v3  Dim,
                                                             b32  Selected )
{
  UNPACK_ENGINE_RESOURCES(Engine);

#if 0
  NotImplemented;
  return {};
#else
  texture *Texture      = &Thumb->Texture;
  camera  *ThumbCamera  = &Thumb->Camera;

  interactable_handle B = InteractWithThumbnailTexture(Engine, Ui, Window, "asset_texture_viewport", Thumb);

  if (Hover(Ui, &B))
  {
    PushRelativeBorder(Ui, V2(Texture->Dim)*V2(-1.f, 1.f), UI_WINDOW_BEZEL_DEFAULT_COLOR, V4(8.f), zDepth_Background);
  }

  if (Selected)
  {
    PushRelativeBorder(Ui, V2(Texture->Dim)*V2(-1.f, 1.f), UI_WINDOW_BEZEL_DEFAULT_COLOR*1.8f, V4(2.f));
  }

  PushForceAdvance(Ui, V2(8, 0));

  /* if (Pressed(Ui, &B)) */
  {
    if (HasGpuMesh(Mesh))
    {
      RenderToTexture_gpu_heap_allocation_Async(&Plat->LoRenderQ, Engine, Thumb, Mesh, {}, 0);
    }
  }

  if (EngineDebug->ResetAssetNodeView)
  {
    Window->Scroll = {};
    Window->CachedScroll = {};

    v3 CenterpointOffset = Dim/-2.f;
    f32 SmallObjectCorrectionFactor = 350.f/Length(CenterpointOffset);
    Thumb->Camera.DistanceFromTarget = LengthSq(CenterpointOffset)*0.50f + SmallObjectCorrectionFactor;
    UpdateGameCamera(World, Plat->ScreenDim, {}, 0.f, {}, &Thumb->Camera, 0.f);
    /* RenderToTexture_Async(&Plat->LoRenderQ, Engine, Thumb, Mesh, {}, 0); */
  }

  return B;

#endif
}


link_internal void
DoAssetWindow(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);
  /* NotImplemented; */

#if 1
  {
    window_layout *Window = GetOrCreateWindow(Ui, "Assets");

    PushWindowStart(Ui, Window);

#if 0
    if (SelectionComplete(Editor->SelectionClicks))
    {
      if (Button(Ui, CSz("New From Selection"), UiId(Window, "NewFromSelectionButton", 0u)))
      {
        if (window_layout *Modal = ModalWindowStart(Ui, "New Asset", UiId(Window, "NewAssetModal", 0u)))
        {
          char Buf[512];
          TextBox(Ui, CSz("Asset Name"), CS(Buf, 512), 512, UiId(Modal, "AssetNameButton", 0u));
          PushWindowEnd(Ui, Modal);
        }
      }
      PushNewRow(Ui);
    }
#endif

#if 0
    if (Button(Ui, CSz("New Asset From Selection"), UiId(Window, "NewFromSelectionButton", 0u)))
    {
      Engine->Editor.NewAssetFromSelection = True;
    }

    PushNewRow(Ui);

    if (Engine->Editor.NewAssetFromSelection)
    {
      TextBox(Ui, CSz("Asset Name"), CS(Engine->Editor.NewAssetFromSelectionFilename, 512), 512, UiId(Window, "AssetNameButton", 0u));
      PushNewRow(Ui);

      if (Button(Ui, CSz("Save"), UiId(Window, "Save Button", 0u)))
      {
        cs NewAssetFromSelectionFilename = CS(Engine->Editor.NewAssetFromSelectionFilename);
        Engine->Editor.NewAssetFromSelection = False;

        world_chunk SaveChunk = GatherVoxelsOverlappingArea(Engine, Editor->Selection.Region, GetTranArena());

        cs SaveName = {};
        if (EndsWith(NewAssetFromSelectionFilename, CSz(".chunk")))
        {
          SaveName = NewAssetFromSelectionFilename;
        }
        else
        {
          SaveName = Concat(NewAssetFromSelectionFilename, CSz(".chunk"), GetTranArena());
        }

        u8_cursor_block_array Bytes = {};

        Serialize(&Bytes, &SaveChunk);
        WriteToFile(Concat(CSz("models/"), SaveName, GetTranArena()), &Bytes);
        /* SerializeChunk(&SaveChunk, Concat(CSz("models/"), SaveName, GetTranArena())); */
      }
    }
#endif
    PushNewRow(Ui);

    DoEditorUi(Ui, Window, &Engine->EngineDebug.AssetWindowViewMode, {}, 0, &DefaultUiRenderParams_Generic);

    switch (Engine->EngineDebug.AssetWindowViewMode)
    {
      case AssetWindowViewMode_AssetFiles:
      {
        render_settings *Settings = &Graphics->Settings;
        filtered_file_traversal_helper_params HelperParams = {Window, FilterFilenamesByLoadableAssetExtensions};
        maybe_file_traversal_node ClickedFileNode = PlatformTraverseDirectoryTreeUnordered(CSz("models"), EngineDrawFileNodesFilteredHelper, u64(&HelperParams) );

        if (ClickedFileNode.Tag)
        {
          EngineDebug->ResetAssetNodeView = True;
          maybe_asset_ptr MaybeAsset = GetOrAllocateAsset(Engine, &ClickedFileNode.Value);

          if (MaybeAsset.Tag)
          {
            asset *Asset = MaybeAsset.Value;

            EngineDebug->SelectedAsset = Asset->Id;

            // We allocated a new asset, better load it
            if (Asset->LoadState == AssetLoadState_Allocated )
            {
              QueueAssetForLoad(&Engine->Stdlib.Plat.LoRenderQ, Asset);
            }
          }
          else
          {
            SoftError("Unable to allocate asset to select!");
          }
        }

      } break;

      case AssetWindowViewMode_AssetTable:
      {
        AcquireFutex(&Engine->AssetSystem.AssetFutex);
        {
          RangeIterator(AssetIndex, ASSET_TABLE_COUNT)
          {
            asset *Asset = Engine->AssetSystem.AssetTable + AssetIndex;
            DoEditorUi(Ui, Window, Asset, CS(AssetIndex), 0);
          }
        }
        ReleaseFutex(&Engine->AssetSystem.AssetFutex);

      } break;
    }

    PushWindowEnd(Ui, Window);
  }

  if (IsValid(&EngineDebug->SelectedAsset))
  {
    local_persist window_layout AssetViewWindow =
      WindowLayout("Asset View", window_layout_flags(WindowLayoutFlag_Align_Right));
    PushWindowStart(Ui, &AssetViewWindow);

    PushTableStart(Ui);

      Assert(EngineDebug->SelectedAsset.FileNode.Type);
      {
        asset *Asset = GetAndLockAssetSync(Engine, &EngineDebug->SelectedAsset);

        Assert(Asset);
        {
          /* asset *Asset = MaybeAsset.Value; */

          PushColumn(Ui, Asset->Id.FileNode.Name);
          PushNewRow(Ui);
          switch (Asset->LoadState)
          {
            case AssetLoadState_Unloaded:
            case AssetLoadState_Allocated:
            case AssetLoadState_Queued:
            case AssetLoadState_Error:
            {
              PushColumn(Ui, ToString(Asset->LoadState));
            } break;

            case AssetLoadState_Loaded:
            {
              switch (Asset->Type)
              {
                InvalidCase(AssetType_Undefined);
                InvalidCase(AssetType_Texture);
                InvalidCase(AssetType_Sound);

                case AssetType_WorldChunk:
                {
                  render_to_texture_group *RTTGroup = &Engine->RTTGroup;

                  world_chunk *Chunk = &Asset->Chunk;

                  asset_thumbnail *Thumb = TryGetPtr(&Editor->AssetThumbnails, 0);
                  if (Thumb == 0) { Thumb = AllocateAssetThumbnail(Plat, &Editor->AssetThumbnails); }

                  b32 Selected = True;
                  NotImplemented;
                  /* interactable_handle B = RenderMeshPreviewToTextureAndInteractWithThumb(Engine, &AssetViewWindow, Thumb, &Model->Mesh, V3(Chunk->Dim), Selected); */
                  /* RenderMeshPreviewIntoWorld(Engine, &Chunk->Mesh, V3(Chunk->Dim), Selected); */
                } break;

                case AssetType_Models:
                {
                  IterateOver(&Asset->Models, Model, ModelIndex)
                  {
                    asset_thumbnail *Thumb = TryGetPtr(&Editor->AssetThumbnails, ModelIndex);
                    if (Thumb == 0) { Thumb = AllocateAssetThumbnail(Plat, &Editor->AssetThumbnails); }

                    b32 Selected = ModelIndex == EngineDebug->ModelIndex;

                    /* NotImplemented; */

                    interactable_handle B = RenderMeshPreviewToTextureAndInteractWithThumb(Engine, &AssetViewWindow, Thumb, &Model->Node->Chunk->Mesh, V3(Model->Node->Chunk->CollisionVolume), Selected);
                    if (Pressed(Ui, &B))
                    {
                      EngineDebug->ModelIndex = ModelIndex;
                    }

                    /* RenderMeshPreviewIntoWorld(Engine, &Model->Mesh, V3(Model->Dim), Selected); */

                    if ( (ModelIndex+1) % 4 == 0)
                    {
                      PushNewRow(Ui);
                      PushForceAdvance(Ui, V2(0, 8));
                    }
                  }
                } break;
              }

              if (EngineDebug->ResetAssetNodeView) { EngineDebug->ResetAssetNodeView = False; }
            } break;

          }
        }

        UnlockAsset(Engine, Asset);
      }
    PushTableEnd(Ui);

    PushWindowEnd(Ui, &AssetViewWindow);
  }
#endif
}

link_internal void
DoLayersWindow(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  window_layout *LayersWindow = GetOrCreateWindow(Ui, "Layers", WindowLayoutFlag_Align_Bottom);
  if (Hotkeys->DeleteEdits->Clicked && Count(&Editor->SelectedEditIndices))
  {
    DeleteSelectedEdits(Engine);
    // Prevent the same keypress from also deleting a hovered entity.
    Hotkeys->DeleteEdits->Clicked = False;
  }
  PushWindowStart(Ui, LayersWindow);

  if (Button(Ui, CSz("New Layer"), UiId(LayersWindow, "new layer", 0ull)))
  {
    NewLayer(Editor);
  }

  if (AtElements(&Editor->Layers).Index)
  {
    PushNewRow(Ui);
  }

  PushTableStart(Ui);

  world_edit_layer *PrevLayer = {};


  s32 LayerEditIndex = -1;
  ui_editor_action ReorderAction = {};
  ui_editor_action DeleteAction = {};
  IterateOver(&Editor->Layers, Layer, LayerIndex)
  {
    PushNewRow(Ui);

    cs Name = CS(Layer->NameBuf);
    b32 LayerSelected = Editor->SelectedLayerIndex == LayerIndex;

    PushTableStart(Ui);
    {

      u32 VisibilityAction = (Layer->Flags & WorldEditLayerFlag_Hidden) ? (1<<UiEditorAction_Show): (1<<UiEditorAction_Hide) ;
      u32 ActionBits =
        (VisibilityAction)                |
        (1 << UiEditorAction_ReorderUp)   |
        (1 << UiEditorAction_ReorderDown) |
        (1 << UiEditorAction_Duplicate)   |
        (1 << UiEditorAction_ExportAsPrefab);


      ui_id BaseId = UiId(LayersWindow, Layer, 0, 0);
      ui_action_result LayerAction = DoEditorActionsButtons(Ui, LayersWindow, BaseId, ActionBits);

      s32 IconIndex = (Layer->Flags & WorldEditLayerFlag_Collapsed) ? UiIconIndex_AngleRight : UiIconIndex_AngleDown;
      if (Button(Ui, &Ui->IconTextureArray, IconIndex, UiId(LayersWindow, "layer expand/contract", Layer, 0)))
      {
        ToggleBitfieldValue(Layer->Flags, WorldEditLayerFlag_Collapsed);

        if (Layer->Flags & WorldEditLayerFlag_Collapsed)
        {
          IterateOver(&Layer->EditIndices, EditIndex, EditIndexIndex)
          {
            auto Edit = GetPtr(&Editor->Edits, *EditIndex);
            if (IsSelected(Edit))
            {
              DeselectEdit(Editor, Edit, EditIndex);
            }
          }

        }
      }

      ui_id NameButtonId = UiId(LayersWindow, Layer, Layer);

      ui_render_params NameParams = DefaultUiRenderParams_Button;
      if (LayerSelected) { NameParams.FStyle = &DefaultSelectedStyle; }

      TextBox(Ui, {}, CS(Layer->NameBuf), NameBuf_Len, NameButtonId, &NameParams);

      if (LClicked(Ui, &NameButtonId))
      {
        Editor->SelectedLayerIndex = LayerIndex;

        // NOTE(Jesse): Clear the list if we didn't want to multi-select
        b32 MultiSelect = Hotkeys->MultiSelect->Pressed;
        IterateOver(&Layer->EditIndices, EditIndex, EII)
        {
          auto Edit = GetPtr(&Editor->Edits, *EditIndex);
          SelectEdit(Editor, Edit, *EditIndex, MultiSelect);
          MultiSelect = True;
        }
      }

      {
        switch (LayerAction.Action)
        {
          case UiEditorAction_NoAction:
          {} break;

          case UiEditorAction_ReorderUp:
          case UiEditorAction_ReorderDown:
          {
            ReorderAction = LayerAction.Action;
            LayerEditIndex = s32(LayerIndex.Index);
          } break;

          case UiEditorAction_Show:
          case UiEditorAction_Hide:
          {
            ToggleBitfieldValue(Layer->Flags, WorldEditLayerFlag_Hidden);
            IterateOver(&Layer->EditIndices, EditIndex, EII)
            {
              world_edit_ptr Edit = GetPtr(&Editor->Edits, *EditIndex);
              MarkOctreeNodesContainingEditDirty(Engine, Edit, GetTranArena());
            }
          } break;

          case UiEditorAction_Expand:
          {
          } break;

          case UiEditorAction_ExportAsPrefab:
          {
            prefab P = {};

            // NOTE(Jesse): If the Upsert overwrites an existing prefab the previous
            // Edits get leaked.  Not that this particularly matters .. but .. it would
            // be kinda nice if that didn't happen.
            Leak("Leaking prefab memory");

            P.Name = CS(Layer->NameBuf);
            P.Edits.Memory = Editor->Memory;

            IterateOver(&Layer->EditIndices, EditIndex, EII)
            {
              world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
              Push(&P.Edits, Edit);
            }

            Upsert(P, &Editor->Prefabs, Editor->Memory);

            auto Blocks = BeginSerialization();
            Serialize(&Blocks, &P);
            FinalizeSerialization(&Blocks, Concat(CSz("prefabs/"), P.Name, CSz(".prefab"), GetTranArena(), 1).Start);

          } break;

          case UiEditorAction_Duplicate:
          {
            auto SrcLayer = Layer;
            auto DstLayer = NewLayer(Editor);

            b32 MultiSelect = Hotkeys->MultiSelect->Pressed;
            IterateOver(&SrcLayer->EditIndices, EditIndex, EditIndexIndex)
            {
              world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
              world_edit_block_array_index DupIndex = {};
              auto *Duplicated = DuplicateEdit(Editor, DstLayer, Edit, &DupIndex);

              SelectEdit(Editor, Duplicated, DupIndex, MultiSelect);
              Duplicated->Flags = Duplicated->Flags & u32(~WorldEditFlag_LayerHidden);

              ApplyEditToOctree(Engine, Duplicated, GetTranArena());
              MultiSelect = True;
            }
          } break;

          InvalidDefaultCase;
        }
      }


      if (Button(Ui, &Ui->IconTextureArray, UiIconIndex_Trash, UiId(LayersWindow, "layer delete", Layer, 0)))
      {
        DeleteAction = UiEditorAction_Delete;
        LayerEditIndex = s32(LayerIndex.Index);
      }
      PushNewRow(Ui);
    }
    PushTableEnd(Ui);

    if ( Layer &&
        (Layer->Flags & WorldEditLayerFlag_Collapsed) == 0)
    {
      PushTableStart(Ui);
      if (AtElements(&Layer->EditIndices).Index == 0)
      {
        PushColumn(Ui, CSz("--- no edits ---"));
        PushNewRow(Ui);
      }
      else
      {
        {
          b32 LayerIsHidden = (Layer->Flags & WorldEditLayerFlag_Hidden) != 0 ;

          world_edit_block_array_index *PrevEditIndex = {};

          IterateOver(&Layer->EditIndices, EditIndex, EditIndexIndex)
          {
            world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
            Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

            const char *NameBuf = Edit->Brush ? Edit->Brush->NameBuf : "no brush";

            u32 VisibilityAction = u32_MAX;
            if (LayerIsHidden)
            {
              VisibilityAction = (Edit->Flags & WorldEditFlag_Hidden) ? (1<<UiEditorAction_Show): (1<<UiEditorAction_HideObstructed) ;
            }
            else
            {
              VisibilityAction = (Edit->Flags & WorldEditFlag_Hidden) ? (1<<UiEditorAction_Show): (1<<UiEditorAction_Hide) ;
            }

            Assert(VisibilityAction != u32_MAX);

            u32 IconBits =
              VisibilityAction                  |
              (1 << UiEditorAction_ReorderUp)   |
              (1 << UiEditorAction_ReorderDown) |
              (1 << UiEditorAction_Duplicate)   |
              (1 << UiEditorAction_SetBrush);

            void *LayerAndEditHash = Cast(void*, u64(HashPointer(Layer) + HashPointer(Edit)));
            ui_id BaseId = UiId(LayersWindow, LayerAndEditHash, 0, 0);
            ui_style *StyleOverride = LayerIsHidden ? &DefaultBlurredStyle : &DefaultStyle ;

            ui_action_result EditReorderAction = DoEditorActionsButtons(Ui, LayersWindow, BaseId, IconBits, StyleOverride);
            switch(EditReorderAction.Action)
            {
              InvalidDefaultCase;

              case UiEditorAction_NoAction: {} break;

              case UiEditorAction_Show:
              case UiEditorAction_HideObstructed:
              case UiEditorAction_Hide:
              {
                ToggleBitfieldValue(Edit->Flags, WorldEditFlag_Hidden);
                MarkOctreeNodesContainingEditDirty(Engine, Edit, GetTranArena());
              } break;

              case UiEditorAction_SetBrush:
              {
                Assert(Editor->CurrentBrush);
                Edit->Brush = Editor->CurrentBrush;
                ReapplyEditToOctree(Engine, Edit, GetTranArena());
              } break;

              case UiEditorAction_Duplicate:
              {
                world_edit_block_array_index DupIndex = {};
                auto *Duplicated = DuplicateEdit(Editor, Layer, Edit, &DupIndex);

                b32 MultiSelect = Hotkeys->MultiSelect->Pressed;
                SelectEdit(Editor, Duplicated, DupIndex, MultiSelect);

                ApplyEditToOctree(Engine, Duplicated, GetTranArena());
              } break;

              case UiEditorAction_ReorderUp:
              {
                if (PrevEditIndex)
                {
                  world_edit *PrevEdit = GetPtr(&Editor->Edits, *PrevEditIndex);
                  Assert(Edit != PrevEdit);
                  ReapplyEditToOctree(Engine, Edit, GetTranArena());
                  ReapplyEditToOctree(Engine, PrevEdit, GetTranArena());

                  auto Tmp = *PrevEditIndex;
                  *PrevEditIndex = *EditIndex;
                  *EditIndex = Tmp;
                }
                else if (PrevLayer)
                {
                  auto MovedEditIndex = *EditIndex;
                  RemoveOrdered(&Layer->EditIndices, EditIndex);
                  Push(&PrevLayer->EditIndices, &MovedEditIndex);
                  SetLayerVisibilityForEdit(Edit, PrevLayer);
                  MarkOctreeNodesContainingEditDirty(Engine, Edit, GetTranArena());
                }

              } break;

              case UiEditorAction_ReorderDown:
              {
                auto NextEditIndexIndex = EditIndexIndex;
                   ++NextEditIndexIndex;

                if (auto NextEditIndex = TryGetPtr(&Layer->EditIndices, NextEditIndexIndex))
                {
                  world_edit *NextEdit = GetPtr(&Editor->Edits, *NextEditIndex);
                  Assert(Edit != NextEdit);
                  ReapplyEditToOctree(Engine, Edit, GetTranArena());
                  ReapplyEditToOctree(Engine, NextEdit, GetTranArena());

                  auto Tmp = *NextEditIndex;
                  *NextEditIndex = *EditIndex;
                  *EditIndex = Tmp;

                  EditIndexIndex = AtElements(&Layer->EditIndices);
                }
                else
                {
                  auto NextLayerIndex = LayerIndex;
                     ++NextLayerIndex;

                  if (auto NextLayer = TryGetPtr(&Editor->Layers, GetIndex(&NextLayerIndex)))
                  {
                    auto MovedEditIndex = *EditIndex;
                    RemoveOrdered(&Layer->EditIndices, EditIndex);
                    Shift(&NextLayer->EditIndices, &MovedEditIndex);
                    SetLayerVisibilityForEdit(Edit, NextLayer);
                    MarkOctreeNodesContainingEditDirty(Engine, Edit, GetTranArena());
                  }

                  EditIndexIndex = AtElements(&Layer->EditIndices);
                }
              }

              break;
            }


            ui_render_params ButtonParams = DefaultUiRenderParams_Button;
            ButtonParams.FStyle = IsSelected(Edit) ? &DefaultSelectedStyle : StyleOverride;

            // One make up for the expand button
            PushBlankIconButton(Ui);

            auto EditSelectButton = PushSimpleButton(Ui, FSz("(%s)", NameBuf), UiId(LayersWindow, "edit select", Edit), &ButtonParams);
            if (Clicked(Ui, &EditSelectButton))
            {
              SelectEdit(Editor, Edit, *EditIndex, Hotkeys->MultiSelect->Pressed);
              Editor->SelectedLayerIndex = LayerIndex;
              if (Edit->Brush)
              {
                Editor->CurrentBrush = Edit->Brush;
              }
            }

            if (Hover(Ui, &EditSelectButton))
            {
              Editor->HotEdit = Edit;
              Editor->HotEditIndex = *EditIndex;
            }


            auto ButtonId = UiId(LayersWindow, "edit delete", Edit, 0);
            ui_render_params Params = DefaultUiRenderParams_Button;
            Params.FStyle = StyleOverride;
            if (Button(Ui, &Ui->IconTextureArray, UiIconIndex_Trash, ButtonId, StyleOverride->Color))
            {
              DeleteEdit(Engine, Edit, EditIndex, Layer);
            }
            PushNewRow(Ui);

            PrevEditIndex = EditIndex;
          }
        }
      }
      PushTableEnd(Ui);
    }

    PrevLayer = Layer;
  }

  if (ReorderAction)
  {
    Assert( ReorderAction == UiEditorAction_ReorderUp  ||
            ReorderAction == UiEditorAction_ReorderDown );
    Assert(LayerEditIndex > -1);

    s32 NextLayerIndex = LayerEditIndex;

    if (ReorderAction == UiEditorAction_ReorderUp)
    {
      NextLayerIndex = Max(0, NextLayerIndex -1);
    }

    if (ReorderAction == UiEditorAction_ReorderDown)
    {
      NextLayerIndex = Min(s32(AtElements(&Editor->Layers).Index-1), s32(NextLayerIndex +1));
    }

    if (NextLayerIndex != LayerEditIndex)
    {
      /* Swap(&Editor->Layers, NextLayerIndex, LayerEditIndex); */

      auto P0 = GetPtr(&Editor->Layers, umm(NextLayerIndex));
      auto P1 = GetPtr(&Editor->Layers, umm(LayerEditIndex));

      auto Tmp = *P0;
      *P0 = *P1;
      *P1 = Tmp;

      {
        IterateOver(&P0->EditIndices, EditIndex, EditIndexIndex)
        {
          world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
          MarkOctreeNodesContainingEditDirty(Engine, Edit, GetTranArena());
        }
      }

      {
        IterateOver(&P1->EditIndices, EditIndex, EditIndexIndex)
        {
          world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
          MarkOctreeNodesContainingEditDirty(Engine, Edit, GetTranArena());
        }
      }
    }
  }

  if (DeleteAction)
  {
    auto Layer = GetPtr(&Editor->Layers, umm(LayerEditIndex));
    IterateOver(&Layer->EditIndices, EditIndex, EditIndexIndex)
    {
      world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
      // NOTE(Jesse): We're deleting the layer here so we don't need
      // to remove the edits one-by-one .. we'll clear the whole thing.
      DeleteEdit(Engine, Edit, EditIndex);
    }

    Layer->EditIndices.ElementCount = 0;

    RemoveOrdered(&Editor->Layers, Layer);
    Editor->SelectedLayerIndex = {INVALID_BLOCK_ARRAY_INDEX};
    LayerIndex = AtElements(&Editor->Layers);
  }

  /* PushNewRow(Ui); */
  PushTableEnd(Ui);
  PushWindowEnd(Ui, LayersWindow);

  if (Editor->SelectedTool != UiEditorTool_Brush &&
      (Editor->Selection.ModMode != SelectionModificationMode_Initialize ||
       Count(&Editor->SelectedEditIndices) == 0))
  {
    UpdateSelectionRegionFromSelectedEdits(World, Editor);
  }
}

link_internal aabb_intersect_result
DoBrushesTool(engine_resources *Engine, b32 ModInProgress)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  auto WorldEditsAABB = EditWorldSelection(Engine);

  window_layout *BrushWindow = GetOrCreateWindow(Ui, "Brush", WindowLayoutFlag_Align_BottomRight);
  PushWindowStart(Ui, BrushWindow);

  DoEditorUi(Ui, BrushWindow, &Editor->BrushWindowMode, {}, 0);

  switch (Editor->BrushWindowMode)
  {
    case BrushWindowMode_Brush:
    {
      base_ptr_relative_edit_block_array UiChangeEvents = BasePtrRelativeEditBlockArray(GetTranArena());
      UiChangeEvents.BasePtr = u64(Editor->CurrentBrush);
      DoBrushDetailsWindow(Engine, Editor->CurrentBrush, BrushWindow, &UiChangeEvents);

      if (HasChanges(&UiChangeEvents))
      {
        Editor->CurrentBrushDirty = True;
      }
    } break;

    case BrushWindowMode_EditInstance:
    {
      world_edit *Edit = TryGetPtr(&Editor->Edits, Editor->EditInstanceDetailsIndex);
      DoEditInstanceDetailsWindow(Engine, Edit, BrushWindow);
    } break;

    case BrushWindowMode_Select:
    {
      u32 SortKeyCount = 0;
      {
        IterateOver(&Editor->LoadedBrushes, Brush, BrushIndex)
        {
          ++SortKeyCount;
        }
      }

      sort_key_string *Keys = Allocate(sort_key_string, GetTranArena(), SortKeyCount);

      {
        u32 Index = 0;
        IterateOver(&Editor->LoadedBrushes, Brush, BrushIndex)
        {
          Keys[Index].Value = CS(Brush->NameBuf);
          Keys[Index].Index = u64(Brush);
          Index++;
        }
      }

      BubbleSort(Keys, SortKeyCount);

      RangeIterator_t(u32, KeyIndex, SortKeyCount)
      {
        auto *Brush = Cast(world_edit_brush*, Keys[KeyIndex].Index);
        if (Brush)
        {
          ui_style *Style = &DefaultStyle;
          if (Brush == Editor->CurrentBrush)
          {
            Style = &DefaultSelectedStyle;
          }

          if (Button(Ui, CS(Brush->NameBuf), UiId(BrushWindow, "brush select", Brush), Style))
          {
            Editor->CurrentBrush = Brush;
          }
          PushNewRow(Ui);
        }
      }
    } break;
  }

  PushWindowEnd(Ui, BrushWindow);



  // NOTE(Jesse): Must come after the settings window draws because the
  // settings window detects and initializes new brushes
  //
  if (SelectionComplete(Editor->Selection.Clicks) && Editor->CurrentBrush)
  {
    if (Editor->Selection.InitialSelect)
    {
      Info("Setting Initial edit state");
      Assert(AtElements(&Editor->SelectedEditIndices).Index == 1);
      Assert(LengthSq(Editor->Selection.Diff) == 0.f);

      auto EditIndex = GetPtr(&Editor->SelectedEditIndices, {});
      world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
      UpdateWorldEditBounds(Engine, Edit, Editor->Selection.Region, GetTranArena());
    }

    if (LengthSq(Editor->Selection.Diff) > 0.f)
    {
      Info("Applying diff to edit buffer");
      world_edit_selection_mode SelectionMode = ComputeSelectionMode(Hotkeys);
      Assert(SelectionMode);
      ApplyDiffToEditBuffer(Engine, Editor->Selection.Diff, &Editor->SelectedEditIndices, SelectionMode);
      Editor->Selection.ModState.ClickedFace = FaceIndex_None;
    }
  }

  return WorldEditsAABB;
}


link_internal cp
GetStampOffset(world *World, rect3cp Bounds, cp ClickedP, v3 Basis)
{
  Basis = Clamp(V3(0.f), Basis, V3(1.f));
  cp Anchor = Canonicalize(World->ChunkDim, Bounds.Min + GetDim(World, Bounds)*Basis);
  return CSub(World, ClickedP, Anchor);
}

link_internal void
DoStampTool(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  if ( Hotkeys->Primary->Clicked &&
       Engine->MousedOverVoxel.Tag &&
       Engine->MousedOverVoxel.Value.Chunks[PickedVoxel_LastEmpty].Node &&
       SelectionComplete(Editor->Selection.Clicks) &&
       Count(&Editor->SelectedEditIndices) )
  {
    cp ClickedP = Engine->MousedOverVoxel.Value.Picks[PickedVoxel_LastEmpty];
    aabb SelectedBounds = GetSelectedEditBounds(World, Editor);
    rect3cp Bounds = SimSpaceToCanonical(World, &SelectedBounds);
    cp Offset = GetStampOffset(World, Bounds, ClickedP, Editor->StampBasis);

    IterateOver(&Editor->Layers, Layer, LayerIndex)
    {
      // Appending copies to this layer must not extend the source iteration.
      umm SourceCount = Count(&Layer->EditIndices);
      for (umm I = 0; I < SourceCount; ++I)
      {
        auto EditIndex = *GetPtr(&Layer->EditIndices, I);
        world_edit *Edit = GetPtr(&Editor->Edits, EditIndex);
        if (IsSelected(Edit))
        {
          world_edit_block_array_index DupIndex = {};
          world_edit *Duplicated = DuplicateEdit(Editor, Layer, Edit, &DupIndex);
          Duplicated->Region.Min = CAdd(World, Edit->Region.Min, Offset);
          Duplicated->Region.Max = CAdd(World, Edit->Region.Max, Offset);

          Duplicated->InstanceEdits = BasePtrRelativeEditBlockArray(Editor->Memory);
          IterateOver(&Edit->InstanceEdits, InstanceEdit, InstanceEditIndex)
          {
            Push(&Duplicated->InstanceEdits, InstanceEdit);
          }

          ApplyEditToOctree(Engine, Duplicated, GetTranArena());
        }
      }
    }
  }
}

link_internal void
DoPrefabTool(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);
  {
    window_layout *Window = GetOrCreateWindow(Ui, "All Prefabs", WindowLayoutFlag_Align_BottomRight);
    PushWindowStart(Ui, Window);

    IterateOver(&Editor->Prefabs, Prefab, PrefabIndex)
    {
      if (Prefab)
      {
        b32 Selected = Editor->SelectedPrefab == Prefab;
        if (Button(Ui, Prefab->Name, UiId(Window, "prefab select", Prefab), Selected))
        {
          Editor->SelectedPrefab = Prefab;
        }
        PushNewRow(Ui);
      }
    }

    PushWindowEnd(Ui, Window);
  }

  {
    window_layout *Window = GetOrCreateWindow(Ui, "Prefab", WindowLayoutFlag_Align_Right);
    PushWindowStart(Ui, Window);
    if (Editor->SelectedPrefab)
    {
      u32 IconBits =
        (1 << UiEditorAction_Save);

      ui_id BaseId = UiId(Window, Editor->SelectedPrefab, 0, 0);
      ui_action_result BrushActionResult = DoEditorActionsButtons(Ui, Window, BaseId, IconBits);
      switch (BrushActionResult.Action)
      {
        case UiEditorAction_NoAction: {} break;

        case UiEditorAction_Save:
        {
          auto P = Editor->SelectedPrefab;
          auto Blocks = BeginSerialization();
          Serialize(&Blocks, P);
          FinalizeSerialization(&Blocks, Concat(CSz("prefabs/"), P->Name, CSz(".prefab"), GetTranArena(), 1).Start);
        } break;

        InvalidDefaultCase;
      }
      PushNewRow(Ui);

      DoEditorUi(Ui, Window, Editor->SelectedPrefab, Editor->SelectedPrefab->Name, 0);
    }
    PushWindowEnd(Ui, Window);
  }

  if ( Editor->SelectedPrefab &&
       Engine->MousedOverVoxel.Tag &&
       Engine->MousedOverVoxel.Value.Chunks[PickedVoxel_LastEmpty].Node &&
       Hotkeys->Primary->Clicked )
  {
    SpawnPrefabInstance(Engine, Editor->SelectedPrefab, Engine->MousedOverVoxel.Value.Picks[PickedVoxel_LastEmpty]);
  }
}

link_internal void
DoEntityTool(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  DoAssetWindow(Engine);

  if ( IsValid(&EngineDebug->SelectedAsset) )
  {
    if (Hotkeys->Primary->Clicked && Engine->MousedOverVoxel.Tag &&
        Engine->MousedOverVoxel.Value.Chunks[PickedVoxel_LastEmpty].Node)
    {
      cp ClickedP = Engine->MousedOverVoxel.Value.Picks[PickedVoxel_LastEmpty];

      entity_id Id = GetFreeEntity(EntityTable);
      entity *E = GetEntity(EntityTable, Id);
      SpawnEntity(E);

      E->AssetId = EngineDebug->SelectedAsset;
      E->P = ClickedP;
    }
  }

}

link_internal void
DoWorldEditor(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  Editor->HotEdit = 0;
  Editor->HotEditIndex = {INVALID_BLOCK_ARRAY_INDEX};

  if (Editor->CurrentBrush == 0)
  {
    world_edit_brush ThisBrush = NewBrush();
    Editor->CurrentBrush = Insert(ThisBrush, &Editor->LoadedBrushes, Editor->Memory);
  }

  b32 ModInProgress = ChordPressed(&Hotkeys->ResizeSelection_AllAxies)         ||
                      ChordPressed(&Hotkeys->ResizeSelection_BothLinearAxies)  ||
                      ChordPressed(&Hotkeys->ResizeSelection_SingleLinearAxis) ||
                      ChordPressed(&Hotkeys->TranslateSelection_Linear)        ||
                      ChordPressed(&Hotkeys->TranslateSelection_Planar)        ;

  if (ChordClicked(&Hotkeys->JumpToStamp))
  {
    Editor->SelectedTool = UiEditorTool_Stamp;
  }

  //
  //
  // Tool Interactions
  //
  //
  aabb_intersect_result WorldEditsAABB = {};
  switch ( Editor->SelectedTool )
  {
    case UiEditorTool_Brush:
    {
      if (Engine->MaybeMouseRay.Tag == Maybe_Yes)
      {
        Editor->HotEdit = GetClosestEditIntersectingRay(Editor, World, &Editor->Edits, &Engine->MaybeMouseRay.Ray, &Editor->HotEditIndex);

        // NOTE(Jesse): Must come before EditWorldSelection because it moves
        // ModMode to Modify, which means we'll pass this test on inserting new edit
        // and accidentally select a different edit when we click to finalize a new edit
        if ( Hotkeys->Primary->Clicked &&
             ModInProgress == False    &&
             Editor->Selection.ModMode != SelectionModificationMode_Initialize )
        {
          if (Editor->HotEdit)
          {
            SelectEdit(Editor, Editor->HotEdit, Editor->HotEditIndex, Hotkeys->MultiSelect->Pressed);
          }
          else
          {
            DeselectAllEdits(Editor);
          }
        }
      }

      DoLayersWindow(Engine);
      WorldEditsAABB = DoBrushesTool(Engine, ModInProgress);

      if ( ChordClicked(&Hotkeys->NewSelection) )
      {
        Ui->RequestedForceCapture = True;

        world_edit_layer *Layer = TryGetSelectedLayer(Editor);
        if (Layer == 0)  { Layer = NewLayer(Editor); }

        world_edit_block_array_index Index = {};
        auto E = NewEdit(Editor, Layer, &Index);
        E->Brush = Editor->CurrentBrush;

        SelectEdit(Editor, E, Index);

        // NOTE(Jesse): Must come after SelectEdit because it sets the ModMode to Modify
        ResetSelection(Editor);
        Editor->Selection.ModMode = SelectionModificationMode_Initialize;
      }

    } break;

    case UiEditorTool_Stamp:
    {
      DoLayersWindow(Engine);
      DoStampTool(Engine);
    } break;

    case UiEditorTool_Prefab:
    {
      DoLayersWindow(Engine);
      DoPrefabTool(Engine);
    } break;

    case UiEditorTool_Entity:
    {
      DoEntityTool(Engine);
    } break;
  }

  //
  //
  // Windows
  //
  //

  {
    window_layout *Window = GetOrCreateWindow(Ui, "Tools");
    PushWindowStart(Ui, Window);
      PushToolbar(Ui, Window, {}, &Editor->SelectedTool);
      if (Editor->SelectedTool == UiEditorTool_Stamp)
      {
        DoEditorUi(Ui, Window, &Editor->StampBasis, CSz("Stamp Basis"), 0);
        Editor->StampBasis = Clamp(V3(0.f), Editor->StampBasis, V3(1.f));
      }
    PushWindowEnd(Ui, Window);
  }


  //
  //
  // Hotkeys
  //
  //


  if ( ChordClicked(&Hotkeys->CenterCamera) )
  {
    Ui->RequestedForceCapture = True;

    if (AtElements(&Editor->SelectedEditIndices).Index)
    {
      if (entity *Ghost = GetCameraGhost(Engine))
      {
        cp SelectionP = GetSelectionCenterP(World, Editor);
        /* if (IsValid(SelectionP)) */
        {
          Ghost->P = SelectionP;
        }
      }
    }
  }

  // Mark edits dirty if they match the current brush and it changed.  Reapply
  // dirty edits to octree.
  {
    b32 CurrentBrushSettingsChanged = Editor->CurrentBrush && Editor->CurrentBrushDirty;
    IterateOver(&Editor->Edits, Edit, EditIndex)
    {
      if (BitfieldIsSet(Edit->Flags, WorldEditFlag_Tombstone)) { continue; }

      if ( IsDirty(Edit) ||
           (Edit->Brush == Editor->CurrentBrush && CurrentBrushSettingsChanged) )
      {
        SetDirty(Edit, False);
        ReapplyEditToOctree(Engine, Edit, GetTranArena());
      }
    }
  }
  Editor->CurrentBrushDirty = False;


  //
  //
  // Draw outlines
  //
  //

  {
    v3 CameraSimP = GetSimSpaceP(World, Camera->CurrentP);

    auto Face = Editor->Selection.ModState.ClickedFace;
    if (Face == FaceIndex_None) { Face = WorldEditsAABB.Face; }

    f32 HiThicknessMod           = 1.5f;
    f32 SelectionThicknessMod    = 3.0f;


    // Selection region
    //
    if (Editor->Selection.ModMode && Editor->Selection.Clicks > 0)
    {
      aabb FinalSelectionAABB = GetSimSpaceRect(World, Editor->Selection.Region);
      r32 BaseThicc = GetSelectionThicknessForDistance( Distance(CameraSimP, GetCenter(&FinalSelectionAABB)) );

      if (Face && ModInProgress)
      {
        /* r32 InsetWidth = 0.25f; */
        r32 InsetWidth  = 0.f;
        v3  HiColor     = RGB_RED;

        HighlightFace(Engine, Face, FinalSelectionAABB, InsetWidth, HiColor, BaseThicc*SelectionThicknessMod*HiThicknessMod);
      }

      DEBUG_DrawSimSpaceAABB(Engine, &FinalSelectionAABB, RGB_GREEN, BaseThicc*SelectionThicknessMod);
    }

    // Highlight moused over voxel
    //
    if (Engine->MousedOverVoxel.Tag)
    {
      v3 HotVoxel = GetHotVoxelForEditMode(Engine, WorldEdit_Mode_Subtractive );
      DEBUG_HighlightVoxel( Engine, HotVoxel, RGB_RED, 0.075f);
    }

    // Highlight edits in the current layer
    //
    {
      if ( world_edit_layer *Layer = TryGetSelectedLayer(Editor) )
      {
        if (IsHidden(Layer) || IsCollapsed(Layer))
        {
          // Do not highlight any edits
        }
        else
        {
          IterateOver(&Layer->EditIndices, EditIndex, EditIndexIndex)
          {
            world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
            Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );

            if (Edit == Editor->HotEdit) continue;
            if (IsSelected(Edit))        continue;
            if (IsHidden(Edit))          continue;

            auto EditAABB = GetSimSpaceAABB(World, Edit->Region);
            random_series S = {u64(Edit)};
            v3 BaseColor = RandomV3Unilateral(&S);

            r32 BaseThicc = GetSelectionThicknessForDistance( Distance(CameraSimP, GetCenter(&EditAABB)) );
            DEBUG_DrawSimSpaceAABB(Engine, &EditAABB, BaseColor, BaseThicc);
          }
        }
      }
    }

    // Highlight currently selected edits
    //
    {
      IterateOver(&Editor->SelectedEditIndices, EditIndex, EditIndexIndex)
      {
        world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
        Assert( BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone) );


        auto EditAABB = GetSimSpaceAABB(World, Edit->Region);
        random_series S = {u64(Edit)};
        v3 BaseColor = RandomV3Unilateral(&S);

        r32 BaseThicc = GetSelectionThicknessForDistance( Distance(CameraSimP, GetCenter(&EditAABB)) );
        if (Face && ModInProgress)
        {
          /* r32 InsetWidth = 0.25f; */
          r32 InsetWidth  = 0.f;
          v3  HiColor     = RGB_RED;

          HighlightFace(Engine, Face, EditAABB, InsetWidth, HiColor, BaseThicc*HiThicknessMod);
        }

        // NOTE(Jesse): This is intentionally after the HighlightFace call; we
        // always wanna highlight that no matter if we're hovering or not
        if (Edit == Editor->HotEdit) continue;

        DEBUG_DrawSimSpaceAABB(Engine, &EditAABB, RGB_YELLOW, BaseThicc);
      }
    }

    // Highlight the hot edit
    //
    if (Editor->HotEdit)
    {
      auto EditAABB = GetSimSpaceAABB(World, Editor->HotEdit->Region);
      r32 BaseThicc = GetSelectionThicknessForDistance( Distance(CameraSimP, GetCenter(&EditAABB)) );
      DEBUG_DrawSimSpaceAABB(Engine, &EditAABB, RGB_PINK, BaseThicc);
    }

  }


#if BONSAI_INTERNAL
  // NOTE(Jesse): Sanity check we keep the selected flag in sync with the array
  IterateOver(&Editor->Edits, Edit, EI)
  {
    if (BitfieldIsSet(Edit->Flags, WorldEditFlag_Tombstone)) { continue; }

    auto SelectedEditIndex = IndexOfValue(&Editor->SelectedEditIndices, &EI);
    if (SelectedEditIndex.Index == INVALID_BLOCK_ARRAY_INDEX)
    {
      Assert(IsSelected(Edit) == False);
    }
    else
    {
      Assert(IsSelected(Edit) == True);
    }
  }
#endif


  // Scan all layers and update their application-order sort ordinal.  I have a
  // feeling this has a better solution, but I'm not sure what that is at the
  // current moment, so I'm just leaving it here for now.
  //
  u32 Ordinal = 0;
  IterateOver(&Editor->Layers, Layer, LayerIndex)
  {
    IterateOver(&Layer->EditIndices, EditIndex, EII)
    {
      world_edit *Edit = GetPtr(&Editor->Edits, *EditIndex);
      Edit->Ordinal = Ordinal++;
    }
  }

}

link_internal void
DrawLod(engine_resources *Engine, shader *Shader, gpu_mapped_element_buffer *Mesh, r32 DistanceSquared, v3 Basis, Quaternion Rotation, v3 Scale );

link_internal b32
CopyLevelShaderPath(char *Dest, cs Path)
{
  umm Length = Path.Count;
  if (Length && Path.Start[Length-1] == 0) { --Length; }
  if (Length >= NameBuf_Len)
  {
    SoftError("Shader path is too long to save in a level (%S).", Path);
    return False;
  }
  if (Length) { CopyString(Path.Start, Dest, Length); }
  Dest[Length] = 0;
  return True;
}

link_internal void
RestoreLevelShaderPath(renderer_2d *Ui, hot_reloadable_file *File, const char *Path)
{
  if (*Path && !StringsMatch(File->File.Path.Start, Path))
  {
    if (IsHeapAllocated(&Ui->Strings, (void*)File->File.Path.Start))
    {
      HeapDeallocate(&Ui->Strings, (void*)File->File.Path.Start);
    }
    File->File.Path = Concat(CS(Path), CSz(""), &Ui->Strings, 1);
    Cast(char*, File->File.Path.Start)[File->File.Path.Count-1] = 0;
    File->LastModified = 0;
  }
}

link_internal b32
HasLevelShaderTerminator(const char *Path)
{
  RangeIterator(Index, NameBuf_Len)
  {
    if (Path[Index] == 0) { return True; }
  }
  return False;
}

link_internal b32
ReadLevelDelimiter(u8_cursor *Bytes)
{
  u64 Delimiter = {};
  if (ReadBytesIntoBuffer(Bytes, Cast(u8*, &Delimiter), sizeof(Delimiter)) == False ||
      Delimiter != LEVEL_FILE_DEBUG_OBJECT_DELIM)
  {
    SoftError("Invalid level section delimiter.");
    return False;
  }
  return True;
}

link_internal b32
SaveLevel(engine_resources *Engine, const char *Filename)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  level_header Header = {};
  Header.WorldCenter        =  World->Center;
  Header.VisibleRegionSize  =  World->VisibleRegionSize;
  Header.Camera             = *Camera;
  Header.RenderSettings     =  Graphics->Settings;
  /* Header.SelectedLayerIndex =  u32(Editor->SelectedLayerIndex.Index); */
  Header.LayerCount         =  u32(AtElements(&Editor->Layers).Index);
  Header.EditCount          =  u32(AtElements(&Editor->Edits).Index);

  RangeIterator(EntityIndex, TOTAL_ENTITY_COUNT)
  {
    if (Spawned(EntityTable[EntityIndex])) { ++Header.EntityCount; }
  }

  shader *Program = &Graphics->TerrainGenRC.Program;
  hot_reloadable_file *Shaping = GetPtr(&Program->FragFiles, SHAPING_USER_SHADER_INDEX);
  hot_reloadable_file *Decoration = GetPtr(&Program->FragFiles, DECORATION_USER_SHADER_INDEX);
  if (!CopyLevelShaderPath(Header.TerrainShapingShader, Shaping->File.Path) ||
      !CopyLevelShaderPath(Header.TerrainDecorationShader, Decoration->File.Path))
  {
    return False;
  }

  u8_cursor_block_array OutputStream = BeginSerialization();
  b32 Result = Serialize(&OutputStream, &Header);
  u64 Delimiter = LEVEL_FILE_DEBUG_OBJECT_DELIM;
  Result &= Serialize(&OutputStream, &Delimiter);

  IterateOver(&Editor->Layers, Layer, LI) { Result &= Serialize(&OutputStream, Layer); }
  Result &= Serialize(&OutputStream, &Delimiter);

  IterateOver(&Editor->Edits, Edit, EI) { Result &= Serialize(&OutputStream, Edit); }
  Result &= Serialize(&OutputStream, &Delimiter);

  RangeIterator(EntityIndex, TOTAL_ENTITY_COUNT)
  {
    entity *E = EntityTable[EntityIndex];
    if (Spawned(E)) { Result &= Serialize(&OutputStream, E); }
  }
  Result &= Serialize(&OutputStream, &Delimiter);

  if (Result) { return FinalizeSerialization(&OutputStream, Filename); }
  CancelSerialization();
  return False;
}

link_export b32
Bonsai_LoadLevel(engine_resources *Engine, cs Filename, thread_local_state *Thread)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  FlushAllQueuesAndSuspendWorkers(Plat);

  u8_cursor Bytes = BeginDeserialization(Filename, GetTranArena());
  level_header Header = {};
  entity *LoadedEntities = 0;
  b32 Result = Bytes.Start && Deserialize(&Bytes, &Header, Thread->PermMemory);

  if (Result)
  {
    Result = Header.EntityCount <= TOTAL_ENTITY_COUNT &&
             HasLevelShaderTerminator(Header.TerrainShapingShader) &&
             HasLevelShaderTerminator(Header.TerrainDecorationShader);
  }
  if (Result) { Result = ReadLevelDelimiter(&Bytes); }

  for (u32 Index = 0; Result && Index < Header.LayerCount; ++Index)
  {
    world_edit_layer Layer = {};
    Result = Deserialize(&Bytes, &Layer, Editor->Memory);
    if (Result) { Push(&Editor->Layers, &Layer); }
  }

  if (Result) { Result = ReadLevelDelimiter(&Bytes); }

  for (u32 Index = 0; Result && Index < Header.EditCount; ++Index)
  {
    world_edit TmpEdit = {};
    Result = Deserialize(&Bytes, &TmpEdit, Editor->Memory);
    if (Result)
    {
      if (BitfieldNotSet(TmpEdit.Flags, WorldEditFlag_Tombstone))
      {
        world_edit *Edit = Push(&Editor->Edits, &TmpEdit);
        if (Edit->Brush)
        {
          Edit->Brush = Upsert(*Edit->Brush, &Editor->LoadedBrushes, Editor->Memory);
        }
      }
    }
  }
  if (Result) { Result = ReadLevelDelimiter(&Bytes); }

  if (Result && Header.EntityCount)
  {
    LoadedEntities = Allocate(entity, GetTranArena(), Header.EntityCount);
  }

  b32 SeenEntitySlots[TOTAL_ENTITY_COUNT] = {};
  RangeIterator_t(u32, Index, Header.EntityCount)
  {
    entity *E = LoadedEntities + Index;
    *E = {};
    E->Emitter = Allocate(particle_system, GetTranArena(), 1);
    *E->Emitter = {};
    Result = Deserialize(&Bytes, E, Thread->PermMemory);
    if (Result)
    {
      Result = E->Id.Index < TOTAL_ENTITY_COUNT && E->Id.Generation &&
               !SeenEntitySlots[E->Id.Index] && Spawned(E) && E->Emitter;
      if (Result) { SeenEntitySlots[E->Id.Index] = True; }
    }

    if (Result == False) break;
  }

  if (Result) { Result = ReadLevelDelimiter(&Bytes); }
  if (Result && Bytes.At != Bytes.End)
  {
    SoftError("Unexpected data at the end of level (%S).", Filename);
    Result = False;
  }

  if (Result)
  {
    IterateOver(&Editor->Layers, Layer, LayerIndex)
    {
      IterateOver(&Layer->EditIndices, EditIndex, Index)
      {
        if (EditIndex->Index >= Header.EditCount)
        {
          SoftError("Invalid edit index in level (%S).", Filename);
          Result = False;
          break;
        }
      }
      if (!Result) { break; }
    }
  }

  FinalizeDeserialization(&Bytes);

  if (Result)
  {
    Editor->NextLayerIndex = Header.LayerCount;

    engine_settings *EngineSettings = &Engine->Settings;
    Header.RenderSettings.ApplicationResolution  = V2(GetApplicationResolution(EngineSettings));
    Header.RenderSettings.ShadowMapResolution    = V2(GetShadowMapResolution(EngineSettings));
    Header.RenderSettings.LuminanceMapResolution = V2(GetLuminanceMapResolution(EngineSettings));
    Header.RenderSettings.iApplicationResolution  = GetApplicationResolution(EngineSettings);
    Header.RenderSettings.iShadowMapResolution    = GetShadowMapResolution(EngineSettings);
    Header.RenderSettings.iLuminanceMapResolution = GetLuminanceMapResolution(EngineSettings);
    Graphics->Settings = Header.RenderSettings;
    *Graphics->Camera = Header.Camera;

    shader *Program = &Graphics->TerrainGenRC.Program;
    RestoreLevelShaderPath(Ui, GetPtr(&Program->FragFiles, SHAPING_USER_SHADER_INDEX), Header.TerrainShapingShader);
    RestoreLevelShaderPath(Ui, GetPtr(&Program->FragFiles, DECORATION_USER_SHADER_INDEX), Header.TerrainDecorationShader);

    for (u32 Index = 0; Index < Header.EntityCount; ++Index)
    {
      entity *Loaded = LoadedEntities + Index;
      entity *E = EntityTable[Loaded->Id.Index];
      particle_system *Emitter = E->Emitter;
      *Emitter = *Loaded->Emitter;
      Emitter->ActiveParticles = 0;
      *E = *Loaded;
      E->Emitter = Emitter;
      FinalizeEntityUpdate(E);
    }

    IterateOver(&Editor->Edits, Edit, EditIndex)
    {
      SetSelected(Edit, False);
      SetDirty(Edit, False);
      SetLayerHidden(Edit, False);
      if (BitfieldNotSet(Edit->Flags, WorldEditFlag_Tombstone))
      {
        ApplyEditToOctree(Engine, Edit, GetTranArena());
      }
    }
  }
  else
  {
    SoftError("Could not deserialize level (%S).", Filename);
  }

  UnsignalFutex(&Plat->WorkerThreadsSuspendFutex);
  return Result;
}

link_internal void
DoLevelWindow(engine_resources *Engine)
{
  UNPACK_ENGINE_RESOURCES(Engine);

  window_layout *Window = GetOrCreateWindow(Ui, "Level");

  //
  // Level Export
  //
  PushWindowStart(Ui, Window);
  PushTableStart(Ui);
    if (Button(Ui, CSz("Export Level"), UiId(Window, "export_level_button", 0ull)))
    {
      const char *Filename = "../bonsai_levels/test.level";
      if (SaveLevel(Engine, Filename) == False)
      {
        SoftError("Could not serialize (%s).", Filename);
      }
    }
  PushTableEnd(Ui);
  PushNewRow(Ui);

  PushTableStart(Ui);
    maybe_file_traversal_node ClickedNode = PlatformTraverseDirectoryTreeUnordered(CSz("../bonsai_levels"), EngineDrawFileNodesHelper, Cast(u64, Window));
  PushTableEnd(Ui);
  PushNewRow(Ui);

  //
  // Level Import
  //
  if (ClickedNode.Tag)
  {
    cs Filename = Concat(ClickedNode.Value.Dir, CSz("/"), ClickedNode.Value.Name, GetTranArena());
#if EMCC
    SoftError("Level loading is not supported on this platform (%S).", Filename);
#else
    char *Copy = Cast(char*, HeapAllocate(&Engine->Heap, Filename.Count));
    if (Copy)
    {
      CopyString(Filename.Start, Copy, Filename.Count);
      if (Engine->RequestedLevelFile.Start)
      {
        HeapDeallocate(&Engine->Heap, (void*)Engine->RequestedLevelFile.Start);
      }
      Engine->RequestedLevelFile = CS(Copy, Filename.Count);
    }
    else
    {
      SoftError("Could not queue level (%S) for loading.", Filename);
    }
#endif
  }
  PushWindowEnd(Ui, Window);
}

link_internal void
DoBrushLayerBlendModeUi(renderer_2d *Ui, window_layout *Window, layer_settings *Element, u32 ParentHash, ui_render_params *Params, base_ptr_relative_edit_block_array *UiChangeEvents, ui_id *OutClickedFieldId)
{
  world_edit_brush *Brush = UiChangeEvents ? Cast(world_edit_brush*, UiChangeEvents->BasePtr) : 0;
  b32 FirstLayer = Brush && Element == &Brush->Layers[0].Settings;
  if (Brush)
  {
    RangeIterator(LayerIndex, Brush->LayerCount)
    {
      brush_layer *Layer = Brush->Layers + LayerIndex;
      if (IsLayerHidden(Layer)) { continue; }
      if (Element == &Layer->Settings) { FirstLayer = True; }
      break;
    }
  }

  if (FirstLayer)
  {
    PushColumn(Ui, CSz("BlendMode"));
    ui_render_params DisabledParams = *Params;
    DisabledParams.FStyle = &DefaultDisabledStyle;
    auto BlendButton = PushSimpleButton(Ui, CSz("Union"), UiId(Window, "first layer blend mode", Element, ParentHash), &DisabledParams);
    if (Hover(Ui, &BlendButton))
    {
      PushTooltip(Ui, CSz("Blend Mode on the first layer is required to be Union"));
    }
    PushNewRow(Ui);
  }
  else
  {
    DoEditorUi(Ui, Window, &Element->BlendMode, CSz("BlendMode"), ParentHash, Params, UiChangeEvents, OutClickedFieldId);
  }
}

link_internal void
DoBrushTypePicker(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents)
{
  b32 Edited = IsEdited(UiChangeEvents, &Element->Type);
  if (Element->Type == BrushLayerType_Noise)
  {
    Edited |= IsEdited(UiChangeEvents, &Element->Noise.Type);
  }
  else if (Element->Type == BrushLayerType_Shape)
  {
    Edited |= IsEdited(UiChangeEvents, &Element->Shape.Type);
  }

  ui_render_params NameParams = DefaultUiRenderParams_Column;
  ui_render_params ButtonParams = DefaultUiRenderParams_Button;
  if (Edited)
  {
    NameParams.FStyle = &DefaultEditedStyle;
    ButtonParams.FStyle = &DefaultEditedStyle;
  }
  PushColumn(Ui, CSz("Type"), &NameParams);

  ui_id ActivateId = UiId(Window, "brush type select toggle", Element, 0);
  cs LayerName = GetBrushLayerUiText(Element, GetTranArena());
  Button(Ui, LayerName, ActivateId, &ButtonParams);
  PushNewRow(Ui);

  ui_id ChangeRecordId = UiId(Window, 0, Element, 0);

  b32 Active = (Ui->Active.Id == ActivateId);
  if (Active)
  {
    poof(
      func (brush_noise_type enum_t) @code_fragment
      {
        enum_t.map(enum_v)
        {
          enum_v.has_tag(ui_skip)?{}
          {
            {
              PushColumn(Ui, CSz("|"));
              ui_id ButtonId = UiId(Window, "brush type select enum_v.name", Element, 0);
              if (Button(Ui, CSz("(enum_v.name.strip_all_prefix)"), ButtonId))
              {
                Element->Type = BrushLayerType_Noise;
                Element->Noise.Type = enum_v.name;
                MaybePushChangeRecord(UiChangeEvents, PrimitiveType_u32, Cast(u32*, &Element->Type), ChangeRecordId);
                MaybePushChangeRecord(UiChangeEvents, PrimitiveType_u32, Cast(u32*, &Element->Noise.Type), ChangeRecordId);
              }
              PushNewRow(Ui);
            }
          }
        }
      }
    )
#include <generated/poof_func.anonymous$brush_noise_type$sSghfAkI.h>

    poof(
      func (brush_shape_type enum_t) @code_fragment
      {
        enum_t.map(enum_v)
        {
          enum_v.has_tag(ui_skip)?{}
          {
            {
              PushColumn(Ui, CSz("|"));
              ui_id ButtonId = UiId(Window, "brush type select enum_v.name", Element, 0);
              if (Button(Ui, CSz("(enum_v.name.strip_all_prefix)"), ButtonId))
              {
                Element->Type = BrushLayerType_Shape;
                Element->Shape.Type = enum_v.name;
                MaybePushChangeRecord(UiChangeEvents, PrimitiveType_u32, Cast(u32*, &Element->Type), ChangeRecordId);
                MaybePushChangeRecord(UiChangeEvents, PrimitiveType_u32, Cast(u32*, &Element->Shape), ChangeRecordId);
              }
              PushNewRow(Ui);
            }
          }
        }
      }
    )
#include <generated/poof_func.anonymous$brush_shape_type$1uwN7gIZ.h>

    auto Input = Ui->Input;
    if (Input->LMB.Clicked || Input->RMB.Clicked || Input->MMB.Clicked || Input->Enter.Clicked)
    {
      Ui->Active = {};
    }
  }

  if (Clicked(Ui, ActivateId))
  {
    Ui->Active.Id = ActivateId;
  }
}

link_internal void
DoWorldEditOpFlagsUi(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents, ui_id *OutClickedFieldId)
{
  struct flag_control
  {
    world_edit_op_flags Flag;
    cs Name;
  };

  flag_control Controls[] = {
    { WorldEditOpFlag_Invert,                CSz("Invert") },
    { WorldEditOpFlag_Normalized,            CSz("Normalized") },
    { WorldEditOpFlag_TextureProjectionRect, CSz("TextureProjectionRect") },
  };

  ui_render_params *Params = &DefaultUiRenderParams_Checkbox;
  ui_id ChangeRecordId = UiId(Window, "world edit op flags", &Element->Flags, u32(ParentHash));

  for (auto Control : Controls)
  {
    ui_id FieldId = UiId(Window, "world edit op flag", &Element->Flags, u32(ParentHash) ^ u32(Control.Flag));
    PushButtonStart(Ui, FieldId, Params->BStyle);

    ui_render_params NameParams = DefaultUiRenderParams_Generic;
    if (IsEdited(UiChangeEvents, &Element->Flags)) { NameParams.FStyle = &DefaultEditedStyle; }
    PushColumn(Ui, Control.Name, &NameParams);

    if (Element->Flags & Control.Flag)
    {
      PushUntexturedQuad(Ui, V2(2.f, 2.f), V2(Params->FStyle->Font.Size.y)-4.f, zDepth_Border, &Global_DefaultCheckboxForeground, DefaultCheckboxPadding, UiElementLayoutFlag_NoAdvance);
    }
    PushUntexturedQuad(Ui, {}, V2(Params->FStyle->Font.Size.y), zDepth_Text, &Global_DefaultCheckboxBackground, DefaultCheckboxPadding, UiElementLayoutFlag_Default);
    PushButtonEnd(Ui);

    if (AnyClicked(Ui, &FieldId) && OutClickedFieldId) { *OutClickedFieldId = ChangeRecordId; }
    if (LClicked(Ui, &FieldId))
    {
      MaybePushChangeRecord(UiChangeEvents, Cast(u32*, &Element->Flags), ChangeRecordId);
      ToggleBitfieldValue_t(world_edit_op_flags, Element->Flags, Control.Flag);
    }
    PushNewRow(Ui);
  }
}

link_internal void
PickColorTextureFilePath(renderer_2d *Ui, window_layout *Window, file_traversal_node *Result, umm ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents)
{
  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(u32(ParentHash ^ umm(Result)));

  PushColumn(Ui, CSz("ColorTexture"));

  ui_id ToggleId = UiId(Window, "texture filename picker", Result, ThisHash);
  cs Name = Result->Name.Start ? Result->Name : CSz("(null)");
  if (ToggleButton(Ui, Name, Name, ToggleId, &DefaultStyle))
  {
    PushNewRow(Ui);

    filtered_file_traversal_helper_params HelperParams = {Window, FilterFilenamesByLoadableAssetExtensions};
    maybe_file_traversal_node ClickedFileNode = PlatformTraverseDirectoryTreeUnordered(CSz("assets/terrain_textures"), EngineDrawFileNodesFilteredHelper, u64(&HelperParams) );

    if (ClickedFileNode.Tag)
    {
      SetToggleButton(Ui, ToggleId, False);

      MaybeDeallocate(&Ui->Strings, Cast(void*, Result->Dir.Start));
      MaybeDeallocate(&Ui->Strings, Cast(void*, Result->Name.Start));

      Result->Type = FileTraversalType_File;
      Result->Dir = CopyString(ClickedFileNode.Value.Dir, &Ui->Strings);
      Result->Name = CopyString(ClickedFileNode.Value.Name, &Ui->Strings);

      MaybePushChangeRecord(UiChangeEvents, Cast(u64*, &Result->Name.Start), ToggleId);
    }
  }

  PushNewRow(Ui);
}

link_internal void
DrawBrushButtons(renderer_2d *Ui, window_layout *Window, layer_settings *Element)
{
  auto Editor = GetEditor();
  IterateOver(&Editor->LoadedBrushes, ThisBrush, BrushIndex)
  {
    if (ThisBrush)
    {
      ui_style *Style = &DefaultStyle;
      if (ThisBrush == Editor->CurrentBrush)
      {
        Style = &DefaultSelectedStyle;
      }

      PushColumn(Ui, CSz("|"));
      if (Button(Ui, CS(ThisBrush->NameBuf), UiId(Window, "brush select 2", ThisBrush), Style))
      {
        Element->Brush = ThisBrush;
      }
      PushNewRow(Ui);

    }
  }
}

link_internal void
DoBrushBrushPicker(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash)
{
  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(u32(ParentHash));

  if (Element->Brush)
  {
    PushColumn(Ui, CSz("Brush"));

    ui_id ActivateId = UiId(Element, Element->Brush, Cast(void*,"brush layer brush pick"), Cast(void*, u64(ThisHash)));
    Button(Ui, CS(Element->Brush->NameBuf), ActivateId);
    PushNewRow(Ui);

    b32 Active = (Ui->Active.Id == ActivateId);
    if (Active)
    {
      DrawBrushButtons(Ui, Window, Element);

      auto Input = Ui->Input;
      if (Input->LMB.Clicked || Input->RMB.Clicked || Input->MMB.Clicked || Input->Enter.Clicked)
      {
        Ui->Active = {};
      }
    }

    if (Clicked(Ui, ActivateId))
    {
      Ui->Active.Id = ActivateId;
    }
  }
  else
  {
    PushColumn(Ui, CSz("(null)"));
    DrawBrushButtons(Ui, Window, Element);
    PushNewRow(Ui);
  }

}

link_internal rtt_framebuffer
GetOrAllocateTextureFramebufferForWorldEdit(rtt_framebuffer_paged_list *Freelist, v2i Dim)
{
  rtt_framebuffer Result = {};
  if (rtt_framebuffer *E = Pop(Freelist))
  {
    Result = *E;
  }
  else
  {
    InitializeRenderToTextureFramebuffer(&Result, Dim, {});
  }
  return Result;
}

link_internal void
SetSubType(layer_settings *Settings, world_edit_op *Dest)
{
  // TODO(Jesse): Refactor such that this is true and we don't have to do this switch?
  //
  /* CAssert(OffsetOf(Settings->Noise.Type) == OffsetOf(Settings.Shape.Type)); */

  switch (Settings->Type)
  {
    case BrushLayerType_Noise: { Dest->SubType = Settings->Noise.Type; } break;
    case BrushLayerType_Shape: { Dest->SubType = Settings->Shape.Type;  } break;
    case BrushLayerType_Brush: { } break;
  }
}

// This function returns the axis indices (0 for x, 1 for y, 2 for z) for the chosen
// orientation.  The 0th returned index (Result[0]) contains the axis index of the
// requested orientation.  The 1st and 2nd indices return the other two ordered
// axes in the same order they appeared in EditDimKeys.
//
// For example, if EditDimKeys contains axes in y, z, x, and we request X-axis
// major orientation, the result will be V3i(0,1,2), corresponding to x,y,z ordering.
//
link_internal v3i
AxisIndicesForOrientation(shape_axis Orientation, sort_key_f32 *EditDimKeys)
{
  v3i Result = V3i(3);

  if (EditDimKeys[0].Index >= 3 || EditDimKeys[1].Index >= 3 || EditDimKeys[2].Index >= 3 ||
      EditDimKeys[0].Index == EditDimKeys[1].Index ||
      EditDimKeys[0].Index == EditDimKeys[2].Index ||
      EditDimKeys[1].Index == EditDimKeys[2].Index)
  {
    Error("Invalid shape axis indices");
    return Result;
  }

  b32 Ascending = EditDimKeys[0].Value <= EditDimKeys[2].Value;
  switch (Orientation)
  {
    case ShapeAxis_Major:  { Result.x = s32(EditDimKeys[Ascending ? 2 : 0].Index); } break;
    case ShapeAxis_Middle: { Result.x = s32(EditDimKeys[1].Index); } break;
    case ShapeAxis_Minor:  { Result.x = s32(EditDimKeys[Ascending ? 0 : 2].Index); } break;
    case ShapeAxis_PosX:
    case ShapeAxis_NegX:   { Result.x = 0; } break;
    case ShapeAxis_PosY:
    case ShapeAxis_NegY:   { Result.x = 1; } break;
    case ShapeAxis_PosZ:
    case ShapeAxis_NegZ:   { Result.x = 2; } break;
    InvalidDefaultCase;
  }

  if (Result.x < 3)
  {
    u32 Next = 1;
    for (u32 Key = 0; Key < 3; ++Key)
    {
      s32 Axis = s32(EditDimKeys[Key].Index);
      if (Axis != Result.x) { Result.E[Next++] = Axis; }
    }
  }
  return Result;
}

link_internal m4
OrientationMatrixForAxis(s32 AxisIndex, Quaternion ParentQuaternion, sort_key_f32 *EditDimKeys)
{
  m4 Result = SDFRotateTransform(ParentQuaternion);
  switch (AxisIndex)
  {
    case 0: // x axis
    {
      Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(0,0,90)));
      Result = SDFRotateTransform(Q2);
    } break;

    case 1: // y axis
    {
      // Cylinders already face the Y axis
    } break;

    case 2: // z axis
    {
      Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(90,0,0)));
      Result = SDFRotateTransform(Q2);
    } break;

    InvalidDefaultCase;
  }

  return Result;
}

link_internal world_edit_op
WorldEditOpForBrushLayer( brush_layer *Layer,
                                rect3  SimEditBounds,
                                   v3  ParentRotation,
                                  v3i  ChunkWorldP,
                              texture *OutTex,
                                  b32 *TexturePending )
{
  world_edit_op Op = {};

  world *World = GetWorld();

  v3 SimChunkMin = GetSimSpaceP(World, ChunkWorldP);
  v3 EditRectRad = GetRadius(&SimEditBounds);

  v3 BasisOffset = Layer->Settings.Offset;
  v3 ChunkRelEditMin = (SimEditBounds.Min - SimChunkMin);
  v3 ChunkRelEditMax = (SimEditBounds.Max - SimChunkMin);
  v3 EditDim = ChunkRelEditMax -  ChunkRelEditMin;

  Op.ChunkRelShapeMin = ChunkRelEditMin;
  Op.ChunkRelShapeMax = ChunkRelEditMax;

  // BubbleSort_descending orders these keys from smallest to largest.
  sort_key_f32 EditDimKeys[3];

  EditDimKeys[0].Index = 0;
  EditDimKeys[0].Value = EditDim.E[0];

  EditDimKeys[1].Index = 1;
  EditDimKeys[1].Value = EditDim.E[1];

  EditDimKeys[2].Index = 2;
  EditDimKeys[2].Value = EditDim.E[2];


  BubbleSort_descending(EditDimKeys, 3);

  /* Assert(EditDimKeys[0].Value <= EditDimKeys[1].Value); */
  /* Assert(EditDimKeys[1].Value <= EditDimKeys[2].Value); */

  Quaternion ParentQuaternion = FromEuler(RadiansFromDegress(ParentRotation)) *
                                FromEuler(RadiansFromDegress(Layer->Settings.Rotation));

  Op.RotTransform = SDFRotateTransform(ParentQuaternion);


  ///

  Op.BrushType = Layer->Settings.Type;
  Op.BlendMode = Layer->Settings.BlendMode;
  Op.ColorMode = Layer->Settings.ColorMode;

  Op.RGBColor = HSVtoRGB(Layer->Settings.HSVColor);

  Op.ValueModifiers = Layer->Settings.ValueFunc;
  Op.ValueBias = Layer->Settings.ValueBias;
  Op.Power = Layer->Settings.Power;

  SetSubType(&Layer->Settings, &Op);

  Op.Flags = Layer->Settings.Flags;
  Op.BasisOffset = BasisOffset;

  {
    if (Layer->Settings.ColorMode == WorldEditColorMode_Texture ||
        Layer->Settings.ColorMode == WorldEditColorMode_TintedTexture)
    {
      if (Layer->Settings.ColorTextureFilePath.Type)
      {
        Assert(Layer->Settings.ColorTextureFilePath.Type == FileTraversalType_File);
        engine_resources *Engine = GetEngineResources();
        asset *Asset = GetOrAllocateAsset(Engine, &Layer->Settings.ColorTextureFilePath).Value;
        if (Asset == 0)
        {
          SoftError("Unable to allocate color texture asset (%S/%S).",
                    Layer->Settings.ColorTextureFilePath.Dir, Layer->Settings.ColorTextureFilePath.Name);
        }
        else if (Asset->LoadState == AssetLoadState_Loaded)
        {
          Assert(Asset->Type == AssetType_Texture);
          Op.ColorMode = Layer->Settings.ColorMode;
          *OutTex = Asset->Texture;
        }
        else if (Asset->LoadState == AssetLoadState_Allocated ||
                 Asset->LoadState == AssetLoadState_Queued)
        {
          if (Asset->LoadState == AssetLoadState_Allocated)
          {
            QueueAssetForLoad(&Engine->Stdlib.Plat.LoRenderQ, Asset);
          }
          *TexturePending = True;
        }
      }
    }
  }

  switch (Layer->Settings.Type)
  {
    case BrushLayerType_Brush:
    {
      world_edit_brush *NestedBrush = Layer->Settings.Brush;
      if (NestedBrush)
      {
        NotImplemented;
      }
    } break;

    case BrushLayerType_Noise:
    {
      noise_layer *Noise = &Layer->Settings.Noise;
      Op.ChannelMask = Noise->ChannelMask;
      switch (Noise->Type)
      {
        case NoiseType_Perlin:
        {
          Op.Period = Noise->Perlin.Period;
        } break;

        case NoiseType_VoronoiLattice:
        case NoiseType_Voronoi:
        {
          auto *Voronoi = &Noise->Voronoi;
          Op.Squareness = Voronoi->Squareness;
          Op.Period = Voronoi->Period;
        } break;

        case NoiseType_RectLattice:
        {
          auto *RectLattice = &Noise->RectLattice;
          Op.Squareness = RectLattice->Jitter;
          Op.Radius = RectLattice->Radius;
          Op.Period = RectLattice->Period;
        } break;

        case NoiseType_White:
        {
          Op.Period = V3(1.f);
        } break;
      }

    } break;

    case BrushLayerType_Shape:
    {
      shape_layer *Shape = &Layer->Settings.Shape;

      Op.Hollow   = Shape->Advanced.Hollow;
      Op.Rounding = Shape->Advanced.Rounding;
      Op.Stretch  =  Shape->Advanced.Stretch;
      Op.Repeat   = Shape->Advanced.Repeat;

      switch(Shape->Type)
      {
        case ShapeType_Rect:
        {
          auto Rect = &Shape->Rect;

          v3 RectDim = Rect->Dim;
          RangeIterator(Index, 3)
          {
            if (RectDim.E[Index] <= 0.f)
            {
              RectDim.E[Index] = EditDim.E[Index] + RectDim.E[Index];
              if (Layer->Settings.Flags & WorldEditOpFlag_Normalized) { RectDim.E[Index] /= EditDim.E[Index]; }
            }
          }
          Op.RectDim = RectDim;
        } break;

        case ShapeType_Sphere:
        {
          auto Sphere = &Shape->Sphere;

          v3 SimSphereOrigin = SimEditBounds.Min + EditRectRad;
          v3 EditRelativeSphereCenter = (SimSphereOrigin - SimEditBounds.Min);

          f32 Rad = Sphere->Radius;
          if (Sphere->Radius <= 0.f)
          {
            Rad = (MinChannel(EditDim)/2.f) + Sphere->Radius;
            if (Layer->Settings.Flags & WorldEditOpFlag_Normalized) { Rad /= (MinChannel(EditDim)); }
          }

          Op.EditRelativeSphereCenter = EditRelativeSphereCenter;
          Op.Radius = Rad;
        } break;

        case ShapeType_Line:
        {
          auto Line = &Shape->Line;
          Op.Radius = Line->Radius;
        } break;

        case ShapeType_Cylinder:
        {
          auto Cylinder = &Shape->Cylinder;
          f32 Radius = Cylinder->Radius;
          f32 Height = Cylinder->Height;

          // OrientedAxies[0] is the axis selected by Orientation. Values (0,1,2) correspond to (x,y,z)
          // OrientedAxies[1] is the minor axis
          // OrientedAxies[2] is the middle axis
          v3i OrientedAxies = AxisIndicesForOrientation(Cylinder->Orientation, EditDimKeys);

          Op.RotTransform = OrientationMatrixForAxis(OrientedAxies.E[0], ParentQuaternion, EditDimKeys);

          if (Radius <= 0.f)
          {
            // Select the minor axis value for the radius
            Radius = Radius + EditDim.E[OrientedAxies.E[1]] / 2.f;
          }

          if (Height <= 0.f)
          {
            // Select the major axis for the height
            //
            // NOTE(Jesse): We divide height by two because the height
            // extends up and down from the middle of the selection.
            Height = (Height/2.f) + EditDim.E[OrientedAxies.E[0]] / 2.f;
            /* Height = (Height/2.f) + (EditDimKeys[2].Value/2.f); */
          }


          Op.Height = Height;
          Op.Radius = Radius;
        } break;

        case ShapeType_Plane:
        {
          auto Plane = &Shape->Plane;
          auto Orientation = Plane->Orientation;

          v3 xAxis = V3(1,0,0);
          v3 yAxis = V3(0,1,0);
          v3 zAxis = V3(0,0,1);

          switch (Orientation)
          {
            InvalidCase(ShapeAxis_Count);

            case ShapeAxis_Major:
            case ShapeAxis_Middle:
            case ShapeAxis_Minor:
            {} break;

            // Traverses the X axis and ascends
            case ShapeAxis_PosX:
            {
              xAxis = Normalize(V3(EditRectRad.x, 0.f, EditRectRad.z));
              yAxis = Normalize(V3(0.f, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;
            // Traverses the X axis and descends
            case ShapeAxis_NegX:
            {
              xAxis = Normalize(V3(EditRectRad.x, 0.f, -EditRectRad.z));
              yAxis = Normalize(V3(0.f, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;


            case ShapeAxis_PosY:
            {
              xAxis = Normalize(V3(0.f, EditRectRad.y, EditRectRad.z));
              yAxis = Normalize(V3(EditRectRad.x, 0.f, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;
            case ShapeAxis_NegY:
            {
              xAxis = Normalize(V3(0.f, EditRectRad.y, -EditRectRad.z));
              yAxis = Normalize(V3(EditRectRad.x, 0.f, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;


            case ShapeAxis_PosZ:
            {
              xAxis = Normalize(V3(0.f, 0.f, EditRectRad.z));
              yAxis = Normalize(V3(EditRectRad.x, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;

            case ShapeAxis_NegZ:
            {
              xAxis = Normalize(V3(0.f, 0.f, EditRectRad.z));
              yAxis = Normalize(V3(-EditRectRad.x, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;
          }

          v3 Plane_SimShapeOrigin = EditRectRad;
          v3 PlaneNormal = zAxis;

          auto PlaneRadius = Plane->Thickness/2.f;
          auto Planed = -1.0f * ( PlaneNormal.x*Plane_SimShapeOrigin.x +
                                  PlaneNormal.y*Plane_SimShapeOrigin.y +
                                  PlaneNormal.z*Plane_SimShapeOrigin.z );

          auto PlanePos = Plane_SimShapeOrigin;

          Op.PlaneNormal = PlaneNormal;
          Op.Planed = Planed;
          Op.PlaneRadius = PlaneRadius;

        } break;

        case ShapeType_Torus:
        {
          auto Torus = &Shape->Torus;

          r32 MinRad = Torus->MinorRadius;
          r32 MajRad = Torus->MajorRadius;

          if (MinRad <= 0.f)
          {
            MinRad += EditDimKeys[0].Value/2.f; 
          }

          if (MajRad <= 0.f)
          {
            // Take the middle dimension for the radius
            MajRad += (EditDimKeys[1].Value/2.f) - MinRad;

            // Orient along the minimum dimension
            switch(EditDimKeys[0].Index)
            {
              case 0:
              {
                Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(0,0,90)));
                Op.RotTransform = SDFRotateTransform(Q2);
              } break;

              case 1:
              {
                // Already facing the Y axis
              } break;

              case 2:
              {
                Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(90,0,0)));
                Op.RotTransform = SDFRotateTransform(Q2);
              } break;

            }
          }

          Op.Radius = MajRad;
          Op.MinorRadius = MinRad;

        } break;

        case ShapeType_Pyramid:
        {
          Op.Radius = Shape->Pyramid.Height;
        } break;

        // @sdf_shape_step(5): Calculate values and bind uniform variables for the new shape
        //
      }
    } break;
  }

  return Op;
}

link_internal aabb
ComputeEditBoundsFromLayerTransforms( brush_layer *Layer,
                                          rect3cp  EditBounds,
                                               v3  ParentRotation,
                                              v3i  ChunkWorldP )
{
  aabb Result = InvertedInfinityRectangle_rect3();

  world *World = GetWorld();

  rect3 SimEditBounds = GetSimSpaceRect(World, EditBounds);
     v3 SimChunkMin = GetSimSpaceP(World, ChunkWorldP);
     v3 EditRectRad = GetRadius(&SimEditBounds);



  v3 BasisOffset = Layer->Settings.Offset;
  v3 ChunkRelEditMin = (SimEditBounds.Min - SimChunkMin);
  v3 ChunkRelEditMax = (SimEditBounds.Max - SimChunkMin);
  v3 EditDim = ChunkRelEditMax -  ChunkRelEditMin;

  sort_key_f32 EditDimKeys[3];

  EditDimKeys[0].Index = 0;
  EditDimKeys[0].Value = EditDim.E[0];

  EditDimKeys[1].Index = 1;
  EditDimKeys[1].Value = EditDim.E[1];

  EditDimKeys[2].Index = 2;
  EditDimKeys[2].Value = EditDim.E[2];


  BubbleSort_descending(EditDimKeys, 3);

  Quaternion ParentQuaternion = FromEuler(RadiansFromDegress(ParentRotation)) *
                                FromEuler(RadiansFromDegress(Layer->Settings.Rotation));

  v3 RectCenter = GetCenter(&SimEditBounds);
  v4 RectRad = V4(EditRectRad, 0);

  m4 Mat = SDFRotateTransform(ParentQuaternion);

  Mat = Abs(Mat);

  /* v3 RotatedRad = Rotate(RectRad, ParentQuaternion); */
  v3 RotatedRad = ( Mat * RectRad ).xyz;

  aabb RectBounds = RectCenterRad(RectCenter, RotatedRad);

  Result = Union(&SimEditBounds, &RectBounds);


  ///
  ///
  ///


  switch (Layer->Settings.Type)
  {
    case BrushLayerType_Brush:
    {
      world_edit_brush *NestedBrush = Layer->Settings.Brush;
      if (NestedBrush)
      {
        NotImplemented;
      }
    } break;

    case BrushLayerType_Noise:
    {
      noise_layer *Noise = &Layer->Settings.Noise;
      switch (Noise->Type)
      {
        case NoiseType_Perlin:
        {
        } break;

        case NoiseType_VoronoiLattice:
        case NoiseType_Voronoi:
        {
          auto *Voronoi = &Noise->Voronoi;
        } break;

        case NoiseType_RectLattice:
        {
          auto *RectLattice = &Noise->RectLattice;
        } break;

        case NoiseType_White:
        {} break;
      }

    } break;

    case BrushLayerType_Shape:
    {
      shape_layer *Shape = &Layer->Settings.Shape;

      switch(Shape->Type)
      {
        case ShapeType_Rect:
        {
          auto Rect = &Shape->Rect;

#if 0
          v3 RectCenter = GetCenter(&SimEditBounds);
          v4 RectRad = V4(EditRectRad, 0);

          m4 Mat = SDFRotateTransform(ParentQuaternion);

          Mat = Abs(Mat);

          /* v3 RotatedRad = Rotate(RectRad, ParentQuaternion); */
          v3 RotatedRad = ( Mat * RectRad ).xyz;

          aabb RectBounds = RectCenterRad(RectCenter, RotatedRad);

          Result = Union(&SimEditBounds, &RectBounds);
#endif

          /* RangeIterator(Index, 3) */
          /* { */
          /*   if (RectDim.E[Index] <= 0.f) */
          /*   { */
          /*     RectDim.E[Index] = EditDim.E[Index] + RectDim.E[Index]; */
          /*     if (Layer->Settings.Normalized) { RectDim.E[Index] /= EditDim.E[Index]; } */
          /*   } */
          /* } */
        } break;

#if 0
        case ShapeType_Sphere:
        {
          auto Sphere = &Shape->Sphere;

          v3 SimSphereOrigin = GetSimSpaceP(World, EditBounds.Min + EditRectRad);
          v3 EditRelativeSphereCenter = (SimSphereOrigin - SimEditBounds.Min);

          f32 Rad = Sphere->Radius;
          if (Sphere->Radius <= 0.f)
          {
            Rad = (MinChannel(EditDim)/2.f) + Sphere->Radius;
            if (Layer->Settings.Normalized) { Rad /= (MinChannel(EditDim)); }
          }

          Op.EditRelativeSphereCenter = EditRelativeSphereCenter;
          Op.Radius = Rad;
        } break;

        case ShapeType_Line:
        {
          auto Line = &Shape->Line;
          Op.Radius = Line->Radius;
        } break;

        case ShapeType_Cylinder:
        {
          auto Cylinder = &Shape->Cylinder;

          f32 Radius = Cylinder->Radius;
          f32 Height = Cylinder->Height;

          if (Radius <= 0.f)
          {
            Radius = Radius + (EditDimKeys[0].Value/2.f);
          }

          if (Height <= 0.f)
          {
            // NOTE(Jesse): We divide height by two because the height
            // extends up and down from the middle of the selection.
            Height = (Height/2.f) + (EditDimKeys[2].Value/2.f);
          }

          switch(EditDimKeys[2].Index)
          {
            case 0:
            {
              Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(0,0,90)));
              Op.RotTransform = SDFRotateTransform(Q2);
            } break;

            case 1:
            {
              // Already facing the Y axis
            } break;

            case 2:
            {
              Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(90,0,0)));
              Op.RotTransform = SDFRotateTransform(Q2);
            } break;

          }

          Op.Height = Height;
          Op.Radius = Radius;
        } break;

        case ShapeType_Plane:
        {
          auto Plane = &Shape->Plane;
          auto Orientation = Plane->Orientation;

          v3 xAxis = V3(1,0,0);
          v3 yAxis = V3(0,1,0);
          v3 zAxis = V3(0,0,1);

          switch (Orientation)
          {
            InvalidCase(ShapeAxis_Count);

            case ShapeAxis_InferFromMajorAxis:
            {} break;

            // Traverses the X axis and ascends
            case ShapeAxis_PosX:
            {
              xAxis = Normalize(V3(EditRectRad.x, 0.f, EditRectRad.z));
              yAxis = Normalize(V3(0.f, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;
            // Traverses the X axis and descends
            case ShapeAxis_NegX:
            {
              xAxis = Normalize(V3(EditRectRad.x, 0.f, -EditRectRad.z));
              yAxis = Normalize(V3(0.f, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;


            case ShapeAxis_PosY:
            {
              xAxis = Normalize(V3(0.f, EditRectRad.y, EditRectRad.z));
              yAxis = Normalize(V3(EditRectRad.x, 0.f, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;
            case ShapeAxis_NegY:
            {
              xAxis = Normalize(V3(0.f, EditRectRad.y, -EditRectRad.z));
              yAxis = Normalize(V3(EditRectRad.x, 0.f, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;


            case ShapeAxis_PosZ:
            {
              xAxis = Normalize(V3(0.f, 0.f, EditRectRad.z));
              yAxis = Normalize(V3(EditRectRad.x, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;

            case ShapeAxis_NegZ:
            {
              xAxis = Normalize(V3(0.f, 0.f, EditRectRad.z));
              yAxis = Normalize(V3(-EditRectRad.x, EditRectRad.y, 0.f));
              zAxis = Normalize(Cross(xAxis, yAxis));
            } break;
          }

          v3 Plane_SimShapeOrigin = EditRectRad;
          v3 PlaneNormal = zAxis;

          auto PlaneRadius = Plane->Thickness/2.f;
          auto Planed = -1.0f * ( PlaneNormal.x*Plane_SimShapeOrigin.x +
                                  PlaneNormal.y*Plane_SimShapeOrigin.y +
                                  PlaneNormal.z*Plane_SimShapeOrigin.z );

          auto PlanePos = Plane_SimShapeOrigin;

          Op.PlaneNormal = PlaneNormal;
          Op.Planed = Planed;
          Op.PlaneRadius = PlaneRadius;

        } break;

        case ShapeType_Torus:
        {
          auto Torus = &Shape->Torus;

          r32 MinRad = Torus->MinorRadius;
          r32 MajRad = Torus->MajorRadius;

          if (MinRad <= 0.f)
          {
            MinRad += EditDimKeys[0].Value/2.f; 
          }

          if (MajRad <= 0.f)
          {
            // Take the middle dimension for the radius
            MajRad += (EditDimKeys[1].Value/2.f) - MinRad;

            // Orient along the minimum dimension
            switch(EditDimKeys[0].Index)
            {
              case 0:
              {
                Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(0,0,90)));
                Op.RotTransform = SDFRotateTransform(Q2);
              } break;

              case 1:
              {
                // Already facing the Y axis
              } break;

              case 2:
              {
                Quaternion Q2 = ParentQuaternion * FromEuler(RadiansFromDegress(V3(90,0,0)));
                Op.RotTransform = SDFRotateTransform(Q2);
              } break;

            }
          }

          Op.Radius = MajRad;
          Op.MinorRadius = MinRad;

        } break;

        case ShapeType_Pyramid:
        {
          Op.Radius = Shape->Pyramid.Height;
        } break;
#else
        default: {} break;
#endif

        // @sdf_shape_step(5): Calculate values and bind uniform variables for the new shape
        //
      }
    } break;
  }

  /* Assert( !AreEqual(&Result, InvertedInfinityRectangle_rect3())); */
  return Result;
}

link_internal b32
LayerContainsEdit(level_editor *Editor, world_edit_layer *Layer, world_edit *Edit)
{
  b32 Result = False;
  IterateOver(&Layer->EditIndices, EditIndex, EditIndexIndex)
  {
    if (GetPtr(&Editor->Edits, *EditIndex) == Edit)
    {
      Result = True;
      break;
    }
  }
  return Result;
}

// Syncs the edit's LayerHidden flag with the visibility of its containing layer
//
link_internal void
SetLayerVisibilityForEdit(world_edit *Edit, world_edit_layer *Layer)
{
  Assert(LayerContainsEdit(GetEditor(), Layer, Edit));
  if (IsHidden(Layer))
  {
    Edit->Flags |= WorldEditFlag_LayerHidden;
  }
  else
  {
    Edit->Flags &= ~u32(WorldEditFlag_LayerHidden);
  }
}
