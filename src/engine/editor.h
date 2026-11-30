
#include <cerrno>
#include <cmath>
#include <cstdlib>

enum brush_window_mode
{
  BrushWindowMode_Brush,
  BrushWindowMode_EditInstance,
  BrushWindowMode_Select,
};

poof(string_and_value_tables(brush_window_mode))
#include <generated/string_and_value_tables$brush_window_mode$hB1AO1Qr.h>

/* #define EDITOR_DEFAULT_SELECTION_THICKNESS (0.15f) */

enum ui_icon_index
{
  UiIconIndex_AngleDown,
  UiIconIndex_AngleLeft,
  UiIconIndex_AngleRight,
  UiIconIndex_AngleUp,

  UiIconIndex_ArrowDown,
  UiIconIndex_ArrowLeft,
  UiIconIndex_ArrowRight,
  UiIconIndex_ArrowUp,

  UiIconIndex_Clone,

  UiIconIndex_CrossCircle,
  UiIconIndex_Cross,

  UiIconIndex_Brush,

  UiIconIndex_Disk,

  UiIconIndex_EyeCrossed,
  UiIconIndex_EyeHatched,
  UiIconIndex_Eye,
  UiIconIndex_EyeOutline,

  UiIconIndex_FileExport,
  UiIconIndex_FileImport,

  UiIconIndex_Add,
  UiIconIndex_Tombstone,

  UiIconIndex_Trash,

  UiIconIndex_Count,
};

enum ui_editor_tool
poof(@gen_ui_toolbar)
{
  UiEditorTool_Brush,
  UiEditorTool_Stamp,
  UiEditorTool_Prefab,
  UiEditorTool_Entity,
};

#if 0
enum ui_layer_toolbar_actions
poof(@gen_ui_toolbar)
{
  LayerToolbarActions_NoAction   poof(@ui_skip),

  LayerToolbarActions_Rename          poof(@ui_display_name({})),
  LayerToolbarActions_Duplicate       ,
  LayerToolbarActions_ExportAsPrefab  ,
  LayerToolbarActions_Delete          ,
  //
  // .. ?
};

enum ui_brush_actions
poof(@gen_ui_toolbar)
{
  UiBrushAction_NoAction poof(@ui_skip),

  UiBrushAction_New,
  UiBrushAction_Save,
  UiBrushAction_Duplicate,
};

enum ui_reorder_action
poof(@gen_ui_toolbar)
{
  UiReorderAction_NoAction    poof(@ui_skip),
  UiReorderAction_Hide        poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Eye)),
  UiReorderAction_ReorderUp   poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_ArrowUp)),
  UiReorderAction_ReorderDown poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_ArrowDown)),
  UiReorderAction_Duplicate   poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Clone)),
  UiReorderAction_SetBrush    poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Brush)),
};

enum ui_layer_edit_actions
poof(@gen_ui_toolbar)
{
  UiLayerEditAction_NoAction  poof(@ui_skip),
  UiLayerEditAction_Delete       poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Trash)),
};

enum ui_brush_layer_actions
poof(@gen_ui_toolbar)
{
  UiBrushLayerAction_NoAction  poof(@ui_skip),

  UiBrushLayerAction_MoveUp    poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_AngleRight)),
  UiBrushLayerAction_MoveDown,
  UiBrushLayerAction_Duplicate,
  UiBrushLayerAction_Delete,
};
#endif


enum ui_editor_action
poof(@gen_ui_toolbar)
{
  UiEditorAction_NoAction       poof(@ui_skip),
  UiEditorAction_New            poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Add)),
  UiEditorAction_Show           poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_EyeOutline)),
  UiEditorAction_Hide           poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Eye)),
  UiEditorAction_HideObstructed poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_EyeHatched)),
  UiEditorAction_ReorderUp      poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_ArrowUp)),
  UiEditorAction_ReorderDown    poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_ArrowDown)),
  UiEditorAction_Duplicate      poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Clone)),
  UiEditorAction_SetBrush       poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Brush)),
  UiEditorAction_ExportAsPrefab poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_FileExport)),
  UiEditorAction_Save           poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Disk)),
  UiEditorAction_Delete         poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_Trash)),
  UiEditorAction_Expand         poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_AngleRight)),
  UiEditorAction_Collapse       poof(@ui_display_texture(.IconTexture = &Ui->IconTextureArray, .IconId = UiIconIndex_AngleDown)),
  UiEditorAction_Count          poof(@ui_skip),
};


//
// NOTE(Jesse): This is more-or-less duplicated in the face_index enum.  Coalesce them?
// @duplicate_face_index_enum
//
// TODO(Jesse): Rename this to `axis_dir` or something..
enum voxel_rule_direction
{
  VoxelRuleDir_PosX,
  VoxelRuleDir_NegX,

  VoxelRuleDir_PosY,
  VoxelRuleDir_NegY,

  VoxelRuleDir_PosZ,
  VoxelRuleDir_NegZ,

  VoxelRuleDir_Count poof(@ui_skip),
};
CAssert(VoxelRuleDir_Count == 6);

poof(string_and_value_tables(voxel_rule_direction))
#include <generated/string_and_value_tables$voxel_rule_direction$7Nxy65A3.h>


enum shape_axis
{
  // NOTE(Jesse): Major,Middle,Minor are used to index into a v3, must be (0,1,2)
  ShapeAxis_Minor  = 0,
  ShapeAxis_Middle = 1,
  ShapeAxis_Major  = 2,

  ShapeAxis_PosX   = 3,
  ShapeAxis_NegX   = 4,

  ShapeAxis_PosY   = 5,
  ShapeAxis_NegY   = 6,

  ShapeAxis_PosZ   = 7,
  ShapeAxis_NegZ   = 8,

  ShapeAxis_Count  = 9 poof(@ui_skip),
};

poof(string_and_value_tables(shape_axis))
#include <generated/string_and_value_tables$shape_axis$gTMQyacg.h>

struct world;

#define EDITOR_UI_VALUE_RANGE_PROTO_DEFAULTS r32 MinValue = 0.f, r32 MaxValue = 1.f
#define EDITOR_UI_VALUE_RANGE_INSTANCE_NAMES MinValue, MaxValue

poof(do_editor_ui_for_primitive_type({s64 u64 s32 u32 s16 u16 s8 u8}));
#include <generated/do_editor_ui_for_primitive_type$208639253$ZI2OgetR.h>


poof(
  for_datatypes(struct)
  func (struct_t)
  {
    struct_t.has_tag(do_editor_ui)?  { do_editor_ui_for_compound_type_decl(struct_t); }
  }
)
#include <generated/poof_builtin.for_datatypes$$mjcSJbiD.h>


link_internal b32
DoEditorUi(renderer_2d *Ui, window_layout *Window, r32 *Value, cs Name, u32 ParentHash, ui_render_params *Params = &DefaultUiRenderParams_Column, base_ptr_relative_edit_block_array *UiChangeEvents = 0, ui_id *OutClickedFieldId = 0, EDITOR_UI_VALUE_RANGE_PROTO_DEFAULTS)
{
  const u32 FloatTextBufferLen = 32;
  local_persist char FloatTextBuffer[FloatTextBufferLen+1] = {};

  b32 Result = {};
  b32 DragClicked = False;
  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(ParentHash ^ u32(u64(Name.Start)));

  ui_render_params NameParams = *Params;
  if (IsEdited(UiChangeEvents, Value)) { NameParams.FStyle = &DefaultEditedStyle; }
  if (Name.Count) { PushColumn(Ui, Name, &NameParams); }

  ui_id BaseInteraction = UiId(Window, 0, Value, ThisHash);
  b32 Editing = Ui->Active.Id == BaseInteraction;

    if (Value)
    {
      r32 StartingValue = *Value;
      /* if (Editing) */
      {
        // NOTE(Jesse): We need this table such that the enclosing one doesn't screw up the formatting for this one.
        //
        PushTableStart(Ui);
        /* if (Button(Ui, CSz("-"), UiId(BaseInteraction.E[0], UiMaskAndCastPointer("decrement"), BaseInteraction.E[2], BaseInteraction.E[3]))) */
        /* { *Value = *Value - 1.f; Result = True; } */

        ui_id DragId = UiId(BaseInteraction.E[0], UiMaskAndCastPointer("drag"), BaseInteraction.E[2], BaseInteraction.E[3]);

        ui_render_params ValueParams = DefaultUiRenderParams_Button;
        if (IsEdited(UiChangeEvents, Value)) { ValueParams.FStyle = &DefaultEditedStyle; }
        if (Ui->Active.Id == DragId)
        {
          if (Ui->Input->Escape.Clicked)
          {
            Ui->Active.Id = {};
          }
          else
          {
            Ui->TextEdit.TextBuffer = FloatTextBuffer;
            Ui->TextEdit.TextBufferLen = FloatTextBufferLen;

            TextBox(Ui, {}, CS(FloatTextBuffer), FloatTextBufferLen, DragId, &ValueParams);

            if (Ui->Active.Id != DragId)
            {
              cs Text = CS(FloatTextBuffer);

              if (Ui->Input->LMB.Clicked && Text.Count == 0)
              {
                // Don't reset the value to 0 if we LMB-clicked away
              }
              else
              {
                r32 ParsedValue = r32(ToF64(&Text));
                *Value = ParsedValue;
                Result = *Value != StartingValue;
              }

            }
          }
        }
        else
        {
          interactable_handle DragButton = PushSimpleButton(Ui, FSz("%.2f", f64(*Value)), DragId, &ValueParams);
          DragClicked = LClicked(Ui, &DragId);
          if (RClicked(Ui, &DragId))
          {
            ZeroMemory(FloatTextBuffer, sizeof(FloatTextBuffer));
            Ui->Active.Id = DragId;
            Ui->TextEdit.TextBuffer = FloatTextBuffer;
            Ui->TextEdit.TextBufferLen = FloatTextBufferLen;
            if (OutClickedFieldId) { *OutClickedFieldId = BaseInteraction; }
          }
          else if (Ui->Input->LMB.Pressed && Pressed(Ui, &DragButton))
          {
            v2 MouseDP = *Ui->MouseDP;
            v2 ScreenDim = *Ui->ScreenDim;
            r32 Delta = {};
            if (ScreenDim.x > 0.f) { Delta += MouseDP.x / ScreenDim.x; }
            if (ScreenDim.y > 0.f) { Delta -= MouseDP.y / ScreenDim.y; }
            if (Ui->Input->Shift.Pressed) { Delta *= 10.f; }
            *Value += Delta;
            Result |= *Value != StartingValue;
          }
        }

        /* if (Button(Ui, CSz("+"), UiId(BaseInteraction.E[0], UiMaskAndCastPointer("increment"), BaseInteraction.E[2], BaseInteraction.E[3]))) */
        /* { *Value = *Value + 1.f; Result = True; } */
        PushTableEnd(Ui);
      }
#if 0
      else
      {
        ui_render_params ValueParams = DefaultUiRenderParams_Button;
        if (IsEdited(UiChangeEvents, Value)) { ValueParams.FStyle = &DefaultEditedStyle; }
        if (Button(Ui, FSz("%.2f", f64(*Value)), BaseInteraction, &ValueParams)) 
        {
          if (LClicked(Ui, &BaseInteraction))
          {
            Ui->Active.Id = BaseInteraction;
          }
          if (OutClickedFieldId) *OutClickedFieldId = BaseInteraction;
        }
      }
#endif

      if (Result) { MaybePushChangeRecord(UiChangeEvents, StartingValue, Value, BaseInteraction); }
    }
    else
    {
      PushColumn(Ui, CSz("(null)"));
    }

  if (Editing && Ui->Active.Id == BaseInteraction)
  {
    if ( (Ui->Input->LMB.Clicked && Result == False && !DragClicked) ||
          Ui->Input->RMB.Clicked  ||
          Ui->Input->MMB.Clicked  ||
          Ui->Input->Enter.Clicked )
    {
      // We clicked something that wasn't the widget, so overwrite the interaction
      Ui->Active = {};
    }
  }

  return Result;
}

link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, b8 *Value, cs Name, u32 ParentHash, ui_render_params *Params = &DefaultUiRenderParams_Checkbox,  base_ptr_relative_edit_block_array *UiChangeEvents = 0, ui_id *OutClickedFieldId = 0)
{
  UNPACK_UI_RENDER_PARAMS(Params);

  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(ParentHash ^ u32(u64(Name.Start)));

  ui_id FieldId = UiId(Window, "toggle", Value, ThisHash);
  interactable_handle ButtonHandle = PushButtonStart(Ui, FieldId, BStyle);

    ui_render_params NameParams = DefaultUiRenderParams_Generic;
    if (IsEdited(UiChangeEvents, Value)) { NameParams.FStyle = &DefaultEditedStyle; }
    PushColumn(Ui, CS(Name), &NameParams);

    if (Value)
    {
      if (*Value)
      {
        PushUntexturedQuad(Ui, V2(2.f, 2.f), V2(Params->FStyle->Font.Size.y)-4.f, zDepth_Border, &Global_DefaultCheckboxForeground, DefaultCheckboxPadding, UiElementLayoutFlag_NoAdvance );
      }
    }
    else
    {
      PushColumn(Ui, CSz("(null)"), Params);
    }

    PushUntexturedQuad(Ui, {}, V2(Params->FStyle->Font.Size.y), zDepth_Text, &Global_DefaultCheckboxBackground, DefaultCheckboxPadding, UiElementLayoutFlag_Default );



  PushButtonEnd(Ui);

  if (Clicked(Ui, &ButtonHandle))
  { 
    MaybePushChangeRecord(UiChangeEvents, Value, FieldId); 
    *Value = !(*Value); 
  }
}

link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, cs *Value, cs Name, u32 ParentHash, ui_render_params *Params = &DefaultUiRenderParams_Column, base_ptr_relative_edit_block_array *UiChangeEvents = 0, ui_id *OutClickedFieldId = 0)
{
  PushColumn(Ui, CS(Name), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
  Value ?
    PushColumn(Ui, *Value, EDITOR_UI_FUNCTION_INSTANCE_NAMES) :
    PushColumn(Ui, CSz("(null)"), EDITOR_UI_FUNCTION_INSTANCE_NAMES);
}

link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, void *Value, cs Name, u32 ParentHash, ui_render_params *Params = &DefaultUiRenderParams_Column, base_ptr_relative_edit_block_array *UiChangeEvents = 0, ui_id *OutClickedFieldId = 0)
{
  /* u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(ParentHash ^ u32(Name.Start)); */
  if (Name.Count) { PushColumn(Ui, CS(Name), Params); }
  Value ?
    PushColumn(Ui, FSz("0x%x",umm(Value)), &DefaultUiRenderParams_Column) :
    PushColumn(Ui, CSz("(null)"), &DefaultUiRenderParams_Column);
  PushNewRow(Ui);
}


poof(do_editor_ui_for_vector_type({v4i v4 v3i v3 v2i v2 Quaternion m4}));
#include <generated/do_editor_ui_for_vector_type$439942138$aOV5NW06.h>


link_internal void
DoEditorUi(renderer_2d *Ui, window_layout *Window, cp *Value, cs Name, u32 ParentHash, ui_render_params *Params = &DefaultUiRenderParams_Column, base_ptr_relative_edit_block_array *UiChangeEvents = 0, ui_id *OutClickedFieldId = 0)
{
  u32 ThisHash = ChrisWellonsIntegerHash_lowbias32(ParentHash ^ u32(u64(Name.Start)));

  DoEditorUi(Ui, Window, &Value->WorldP, CSz("WorldP"), ThisHash, Params, UiChangeEvents);
  DoEditorUi(Ui, Window, &Value->Offset, CSz("Offset"), ThisHash, Params, UiChangeEvents);
}

poof(string_and_value_tables(maybe_tag))
#include <generated/string_and_value_tables$maybe_tag$xIYBNCnl.h>
poof(do_editor_ui_for_enum(maybe_tag))
#include <generated/do_editor_ui_for_enum$maybe_tag$JeOZeCfJ.h>

poof(string_and_value_tables(data_type))
#include <generated/string_and_value_tables$data_type$sJByhFNk.h>
poof(do_editor_ui_for_enum(data_type))
#include <generated/do_editor_ui_for_enum$data_type$7YRdBpb0.h>

poof(do_editor_ui_for_enum(shape_axis))
#include <generated/do_editor_ui_for_enum$shape_axis$bPbFio4h.h>

poof(do_editor_ui_for_enum(voxel_rule_direction))
#include <generated/do_editor_ui_for_enum$voxel_rule_direction$X4PL8YDV.h>

poof(do_editor_ui_for_compound_type(rect3))
#include <generated/do_editor_ui_for_compound_type$rect3$dx6VpOco.h>

poof(do_editor_ui_for_compound_type(rect3i))
#include <generated/do_editor_ui_for_compound_type$rect3i$FQc5Ov0Q.h>

poof(do_editor_ui_for_compound_type(rect3cp))
#include <generated/do_editor_ui_for_compound_type$rect3cp$J0ycZHCn.h>

poof(block_array_h(asset_thumbnail, {8}, {}))
#include <generated/block_array_h$asset_thumbnail.688856411.0$2SmsDS6M.h>

poof(do_editor_ui_for_compound_type(ray))
#include <generated/do_editor_ui_for_compound_type$ray$7N9vrNUe.h>

poof(do_editor_ui_for_compound_type(maybe_ray))
#include <generated/do_editor_ui_for_compound_type$maybe_ray$SbOLokff.h>

enum selection_modification_mode
poof(@gen_string_and_value_tables @do_editor_ui)
{
  SelectionModificationMode_None,       // Not modifying the selection
  SelectionModificationMode_Initialize, // Initializing a new selection area
  SelectionModificationMode_Modify,     // Modifying the current selection area
};

struct selection_modification_state
{
  // NOTE(Jesse): This is the source of truth for if we're modifying the selection
  face_index ClickedFace;
  v3 ClickedP[2];
};

enum brush_noise_type
{
  NoiseType_Perlin         = 0,
  NoiseType_Voronoi        = 1,
  NoiseType_VoronoiLattice = 2,
  NoiseType_White          = 3,
  NoiseType_RectLattice    = 4,
};

poof(string_and_value_tables(brush_noise_type))
#include <generated/string_and_value_tables$brush_noise_type$GwLeXCFP.h>
poof(radio_button_group_for_enum(brush_noise_type));
#include <generated/radio_button_group_for_enum$brush_noise_type$nfOimsYW.h>
poof(do_editor_ui_for_enum(brush_noise_type))
#include <generated/do_editor_ui_for_enum$brush_noise_type$5bras2Gy.h>

poof(do_editor_ui_for_radio_enum(brush_window_mode))
#include <generated/do_editor_ui_for_radio_enum$brush_window_mode$pKUsmiyj.h>
















enum world_edit_selection_mode
{
  SelectionMode_Noop,

  SelectionMode_ResizeSingleLinearAxis,
  SelectionMode_ResizeBothLinearAxies,
  SelectionMode_ResizeAllAxies,

  SelectionMode_TranslateLinear,
  SelectionMode_TranslatePlanar,
};
poof(string_and_value_tables(world_edit_selection_mode))
#include <generated/string_and_value_tables$world_edit_selection_mode$ItYwLShJ.h>

enum world_edit_tool
{
  WorldEdit_Tool_Disabled,      // poof(@ui_skip)
  WorldEdit_Tool_Select,        // world_edit_selection_mode
  /* WorldEdit_Tool_Brush,         // world_edit_brush_type */
  WorldEdit_Tool_Eyedropper,
  WorldEdit_Tool_BlitEntity,
  /* WorldEdit_Tool_StandingSpots, // Recomputes standing spots for an area */
};

enum world_edit_brush_type
{
  WorldEditBrushType_Disabled poof(@no_serialize), // poof(@ui_skip)
  WorldEditBrushType_Layered,
  WorldEditBrushType_Simple,
};

enum world_edit_blend_mode
{
  WorldEdit_Mode_Union,
  WorldEdit_Mode_Intersection,
  WorldEdit_Mode_Difference,

  WorldEdit_Mode_SmoothUnion        poof(@ui_skip),
  WorldEdit_Mode_SmoothIntersection poof(@ui_skip),
  WorldEdit_Mode_SmoothDifference   poof(@ui_skip),

  WorldEdit_Mode_Additive,    // Adds layer value to noise value
  WorldEdit_Mode_Subtractive, // Subtracts layer value from noise value
  WorldEdit_Mode_Multiply,

  WorldEdit_Mode_Disabled poof(@ui_skip),
};

enum world_edit_color_mode
{
  WorldEditColorMode_Color,
  WorldEditColorMode_Texture,
  WorldEditColorMode_TintedTexture poof(@ui_skip),
};

enum world_edit_blend_mode_modifier poof(@bitfield)
{
  WorldEdit_Modifier_None           =     0,

  /* WorldEdit_ValueModifier_Surface   = (1<<0), */
  WorldEdit_ValueModifier_ClampPos  = (1<<1),
  WorldEdit_ValueModifier_ClampNeg  = (1<<2),
  /* WorldEdit_ValueModifier_Threshold = (1<<3), */

  /* WorldEdit_ColorModifier_Discard   = (1<<4), */

  // NOTE(Jesse): Unsupported for now, unclear if it will be again ..
  // WorldEdit_Modifier_Flood    = xxxx,
};








// TODO(Jesse): Probably do perlin/voronoi in terms of this?
struct generic_noise_params
{
  r32 Threshold = 3.0f;
   v3 Period    = {{8.f, 8.f, 8.f}}; poof(@ui_value_range(0.1f, 20.f))
  r32 Amplitude = 8.f;               poof(@ui_value_range(0.1f, 20.f))
   /* v3 HSVColor  = DEFAULT_HSV_COLOR; */
   v3 RGBColor  = DEFAULT_RGB_COLOR;
};

// TODO(Jesse): Get rid of zMin
#define UNPACK_NOISE_PARAMS(P)                                          \
  v3i WorldChunkDim = GetWorldChunkDim();                               \
  v3i           Dim = Chunk->Dim;                                       \
  r32        Thresh = Cast(generic_noise_params*, (P))->Threshold;      \
  s64          zMin = s64(Cast(generic_noise_params*, (P))->Threshold); \
  v3         Period = Cast(generic_noise_params*, (P))->Period;         \
  s32     Amplitude = s32(Cast(generic_noise_params*, (P))->Amplitude); \
  v3       RGBColor = Cast(generic_noise_params*, (P))->RGBColor;       \
  v3i     SrcToDest = {}


struct white_noise_params
poof(@do_editor_ui)
{
};

struct rectangular_lattice_params
poof(@do_editor_ui @ui_inline_unnamed)
{
  r32 Radius = 2.f;
  f32 Jitter = 0.5f;
  v3  Period = {{10.f, 10.f, 10.f}}; poof(@ui_value_range(0.1f, 20.f))
};


struct perlin_noise_params
poof(@do_editor_ui @ui_inline_unnamed)
{
  v3 Period = {{8.f, 8.f, 8.f}}; poof(@ui_value_range(0.1f, 20.f))
};

poof(are_equal(perlin_noise_params))
#include <generated/are_equal$perlin_noise_params$JtR12u5E.h>

struct voronoi_noise_params
poof(@do_editor_ui @ui_inline_unnamed)
{
  v3  Period    = {{10.f, 10.f, 10.f}}; poof(@ui_value_range(0.1f, 20.f))
  r32 Squareness;
  r32 MaskChance; poof(@ui_skip)
};


poof(string_and_value_tables(world_edit_blend_mode_modifier))
#include <generated/string_and_value_tables$world_edit_blend_mode_modifier$FucW9f3b.h>

poof(do_editor_ui_for_enum(world_edit_blend_mode_modifier))
#include <generated/do_editor_ui_for_enum$world_edit_blend_mode_modifier$6namgpW4.h>




poof(toggle_button_group_for_enum(engine_debug_view_mode))
#include <generated/toggle_button_group_for_enum$engine_debug_view_mode$OBOOteAB.h>



poof(do_editor_ui_for_radio_enum(asset_window_view_mode))
#include <generated/do_editor_ui_for_radio_enum$asset_window_view_mode$lMRbvpyU.h>

poof(string_and_value_tables(world_edit_blend_mode))
#include <generated/string_and_value_tables$world_edit_blend_mode$Z88mXmww.h>

poof(do_editor_ui_for_enum(world_edit_blend_mode))
#include <generated/do_editor_ui_for_enum$world_edit_blend_mode$ITuHG7Q5.h>

poof(string_and_value_tables(world_edit_color_mode))
#include <generated/string_and_value_tables$world_edit_color_mode$CQeeYSKg.h>

poof(do_editor_ui_for_enum(world_edit_color_mode))
#include <generated/do_editor_ui_for_enum$world_edit_color_mode$MqK2YR2K.h>


poof(do_editor_ui_for_radio_enum(world_edit_tool))
#include <generated/do_editor_ui_for_radio_enum$world_edit_tool$BXQXRfXE.h>

poof(do_editor_ui_for_radio_enum(world_edit_brush_type))
#include <generated/do_editor_ui_for_radio_enum$world_edit_brush_type$dsitLnbW.h>








/* enum world_update_op_shape_type */
/* { */
/*   type_world_update_op_shape_params_noop, */

/*   type_world_update_op_shape_params_sphere, */
/*   type_world_update_op_shape_params_rect, */
/*   type_world_update_op_shape_params_cylinder, */
/*   type_world_update_op_shape_params_asset, */
/*   type_world_update_op_shape_params_chunk_data, */

/*   type_world_update_op_shape_params_count, */
/* }; */

/* poof(string_and_value_tables(world_update_op_shape_type)) */
/* #include <generated/string_and_value_tables_world_update_op_shape_type.h> */


struct asset;
struct world_update_op_shape_params_asset
{
  asset_id AssetId;
       u64 ModelIndex;
        cp Origin;
};

struct world_update_op_shape_params_chunk_data
{
  chunk_data Data;
          v3 SimSpaceOrigin;
};

struct world_update_op_shape_params_rect
poof(@do_editor_ui)
{
  v3 Dim;
};

struct world_update_op_shape_params_sphere
poof(@do_editor_ui)
{
   cp Location; poof(@ui_skip)
  f32 Radius; // 0 defaults to filling the minimum radius on the selection area
};


struct world_update_op_shape_params_line
{
   cp P0; poof(@ui_skip)
   cp P1; poof(@ui_skip)
  r32 Radius = 10.f;
};

struct world_update_op_shape_params_cylinder
poof(@do_editor_ui @serdes @version(1))
{
  r32 Radius = 0.f;
  r32 Height = 0.f;

  shape_axis Orientation;
};

struct world_update_op_shape_params_cylinder_0
poof(@serdes @default_marshal(world_update_op_shape_params_cylinder))
{
  r32 Radius = 0.f;
  r32 Height = 0.f;
};

struct world_update_op_shape_params_plane
poof(@do_editor_ui)
{
  shape_axis Orientation;
  f32 Thickness = 2.f;
};

struct world_update_op_shape_params_torus
poof(@do_editor_ui)
{
  f32 MajorRadius;
  f32 MinorRadius;
};


struct world_update_op_shape_params_pyramid
poof(@do_editor_ui)
{
  f32 Height;
};


// @sdf_shape_step(2): Add new asset struct here
//

#if 0
struct world_edit_shape
{
  world_update_op_shape_type Type;
  union poof(@d_union_type_target)
  {
    world_update_op_shape_params_sphere     world_update_op_shape_params_sphere;
    world_update_op_shape_params_rect       world_update_op_shape_params_rect;
    world_update_op_shape_params_asset      world_update_op_shape_params_asset;
    world_update_op_shape_params_chunk_data world_update_op_shape_params_chunk_data;
  };
};

struct world_edit_brush_constraints
{
  world_edit_shape         Shape;

  world_edit_blend_mode          Mode;
  world_edit_blend_mode_modifier Modifier;

  // NOTE(Jesse): If Modifier is Flood, this is set to where the flood should start
  //
  // NOTE(Jesse): This was causing problems; it was getting cold-set to the
  // position of the voxel hovered by the cursor, which made fireballs not work
  // correctly.  Since it's not actually used in any meaningful way I took it
  // off the brush struct and stuffed the value of the flood origin to the
  // center P of whatever the flood shape is.
  //
  /* v3 SimFloodOrigin; */
};

poof(do_editor_ui_for_compound_type(world_edit_brush_constraints))
#include <generated/do_editor_ui_for_compound_type_world_edit_brush.h>
#endif








enum brush_shape_type
{
  ShapeType_Rect     = 0,
  ShapeType_Sphere   = 1,
  ShapeType_Line     = 2,
  ShapeType_Cylinder = 3,
  ShapeType_Plane    = 4, poof(@ui_skip)
  ShapeType_Torus    = 5,
  ShapeType_Pyramid  = 6,

  // @sdf_shape_step(1): Add shape types here
  //
};
poof(string_and_value_tables(brush_shape_type))
#include <generated/string_and_value_tables$brush_shape_type$xKcixFBi.h>

struct shape_layer_advanced_params
poof(@do_editor_ui)
{
  r32 Hollow;
  r32 Rounding;
   v3 Stretch;
   v3 Repeat;
   v3 __Rotation; poof(@ui_skip) // NOTE(Jesse): Everyone has this now.
};

struct shape_layer
poof(@do_editor_ui)
{
  brush_shape_type Type; poof(@ui_skip)

  // NOTE(Jesse): Intentionally not a d-union such that you can toggle between
  // them and your parameter selections stay intact.
  world_update_op_shape_params_rect     Rect;     poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Rect))
  world_update_op_shape_params_sphere   Sphere;   poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Sphere))
  world_update_op_shape_params_line     Line;     poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Line))
  world_update_op_shape_params_cylinder Cylinder; poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Cylinder))
  world_update_op_shape_params_plane    Plane;    poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Plane))
  world_update_op_shape_params_torus    Torus;    poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Torus))
  world_update_op_shape_params_pyramid  Pyramid;  poof(@ui_display_name({}) @ui_display_condition(Element->Type == ShapeType_Pyramid))
  // @sdf_shape_step(6): Add an instance of the new shape here
  //


  // NOTE(Jesse): Just in another struct for the UI
  shape_layer_advanced_params Advanced;
};

poof(are_equal(shape_layer))
#include <generated/are_equal$shape_layer$eaaunpug.h>

poof(gen_constructor(shape_layer))
#include <generated/gen_constructor$shape_layer$lxk2m7As.h>

// NOTE(Jesse): This is intentionally not a d_union such that you can flip
// between different noise selections and your parameters stay intact.
struct noise_layer
poof(
    @do_editor_ui
    @ui_inline_unnamed
    @version(4)
  )
{
  brush_noise_type Type; poof(@ui_skip)

  white_noise_params         White;       poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_White))
  perlin_noise_params        Perlin;      poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_Perlin))
  voronoi_noise_params       Voronoi;     poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_Voronoi || Element->Type == NoiseType_VoronoiLattice ))
  rectangular_lattice_params RectLattice; poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_RectLattice))

  v3 ChannelMask = {{1.f, 1.f, 1.f}}; poof(@ui_value_range(0.f, 1.f))

  // NOTE(Jesse): Unused
  r32 Power = 1.f; poof(@ui_skip)
};
poof(are_equal(noise_layer))
#include <generated/are_equal$noise_layer$o9FHFthT.h>

struct noise_layer_3
{
  brush_noise_type Type;
  white_noise_params White;
  perlin_noise_params Perlin;
  voronoi_noise_params Voronoi;
  rectangular_lattice_params RectLattice;
  r32 Power = 1.f;
};

struct noise_layer_2
poof( @do_editor_ui )
{
  brush_noise_type Type; poof(@ui_skip)

  white_noise_params   White;   poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_White))
  perlin_noise_params  Perlin;  poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_Perlin))
  voronoi_noise_params Voronoi; poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_Voronoi))

  r32 Power = 1.f;
};

struct noise_layer_1
{
  brush_noise_type Type; poof(@ui_skip)

  white_noise_params   White;   poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_White))
  perlin_noise_params  Perlin;  poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_Perlin))
  voronoi_noise_params Voronoi; poof(@ui_display_name({}) @ui_display_condition(Element->Type == NoiseType_Voronoi))
};

struct noise_layer_0
{
  brush_noise_type Type;

  perlin_noise_params  Perlin;
  voronoi_noise_params Voronoi;
};


link_internal void
Marshal(noise_layer_3 *Stored, noise_layer *Live)
{
  poof(default_marshal(noise_layer_3))
#include <generated/default_marshal$noise_layer_3$6fdixNQG.h>
  Live->ChannelMask = V3(1.f);
}

link_internal void
Marshal(noise_layer_2 *Stored, noise_layer *Live)
{
  poof(default_marshal(noise_layer_2))
#include <generated/default_marshal$noise_layer_2$GnFktdu2.h>
  Live->ChannelMask = V3(1.f);
}

link_internal void
Marshal(noise_layer_1 *Stored, noise_layer *Live)
{
  poof(default_marshal(noise_layer_1))
#include <generated/default_marshal$noise_layer_1$NkcdAQWU.h>
  Live->ChannelMask = V3(1.f);
}

link_internal void
Marshal(noise_layer_0 *Stored, noise_layer *Live)
{
  poof(default_marshal(noise_layer_0))
#include <generated/default_marshal$noise_layer_0$SPD8HR66.h>
  Live->ChannelMask = V3(1.f);
}





enum brush_layer_type
{
  BrushLayerType_Noise,
  BrushLayerType_Shape,
  BrushLayerType_Brush poof(@ui_skip),
};

poof(string_and_value_tables(brush_layer_type))
#include <generated/string_and_value_tables$brush_layer_type$vxwTh5JE.h>

poof(do_editor_ui_for_enum(brush_layer_type))
#include <generated/do_editor_ui_for_enum$brush_layer_type$gI8rX3KY.h>

link_internal b32
AreEqual(world_edit_brush *Thing1, world_edit_brush *Thing2);

struct smooth_blend_params
poof(@serdes @do_editor_ui)
{
  r32 ValueBlend; poof(@ui_value_range(-1.f,  1.f)) 
  r32 ColorBlend; poof(@ui_value_range(-1.f,  1.f))
};

poof(are_equal(smooth_blend_params))
#include <generated/are_equal$smooth_blend_params$1BKKOP84.h>

enum world_edit_op_flags
poof(@bitfield @do_editor_ui)
{
  WorldEditOpFlag_None,

  WorldEditOpFlag_Invert     = 1<<0,
  WorldEditOpFlag_Normalized = 1<<1,
  WorldEditOpFlag_Disabled   = 1<<2 poof(@ui_skip),

  // Projection is spherical if this is not set
  WorldEditOpFlag_TextureProjectionRect = 1<<3,
};
poof(string_and_value_tables(world_edit_op_flags))
#include <generated/string_and_value_tables$world_edit_op_flags$SU5qQiCc.h>

struct layer_settings
poof(@do_editor_ui @serdes @version(5))
{
  brush_layer_type      Type;      poof(@custom_ui(DoBrushTypePicker(Ui, Window, Element, ThisHash, UiChangeEvents)))
  world_edit_blend_mode BlendMode; poof(@custom_ui(DoBrushLayerBlendModeUi(Ui, Window, Element, ThisHash, Params, UiChangeEvents, OutClickedFieldId)))

  world_edit_color_mode ColorMode;
  file_traversal_node ColorTextureFilePath;
  poof(
    @custom_ui(
      if (Element->ColorMode == WorldEditColorMode_Texture ||
          Element->ColorMode == WorldEditColorMode_TintedTexture )
      {
        PickColorTextureFilePath(Ui, Window, &Element->ColorTextureFilePath, ThisHash, UiChangeEvents);
      }
    )
  )

  f32 TextureScale = 1.f;
  poof(@ui_display_condition(Element->ColorMode == WorldEditColorMode_Texture || Element->ColorMode == WorldEditColorMode_TintedTexture ))

  // NOTE(Jesse): The color picker operates in HSV, so we need this to be HSV for now
  v3 HSVColor = DEFAULT_HSV_COLOR;
  poof(
    @custom_ui(
      if (Element->ColorMode == WorldEditColorMode_Color ||
          Element->ColorMode == WorldEditColorMode_TintedTexture )
      {
        DoColorPickerToggle(Ui, Window, &Element->HSVColor, False, ThisHash, UiChangeEvents);
      }
    )
  )

  noise_layer Noise; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Noise))
  shape_layer Shape; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Shape))

  world_edit_brush *Brush;
  poof(
    @ui_display_name({})
    @ui_display_condition(Element->Type == BrushLayerType_Brush)
    @custom_ui( DoBrushBrushPicker(Ui, Window, Element, ThisHash) )
  )

  //
  // Common across brush types
  //

  v3 Offset;
  v3 Rotation;

  // NOTE(Jesse): Would prefer to just have this be a u32 as normal, but I didn't
  // have a good way of feeding it to the UI layer, so it's strongly typed
  world_edit_op_flags Flags; poof(@custom_ui(DoWorldEditOpFlagsUi(Ui, Window, Element, ThisHash, UiChangeEvents, OutClickedFieldId)))

  r32 ValueBias;  poof(@ui_value_range(-1.f,  1.f))
  r32 Power = 1.f;
  world_edit_blend_mode_modifier ValueFunc;

  smooth_blend_params Smoothing; poof(@ui_display_condition(Element->BlendMode == WorldEdit_Mode_SmoothUnion))

  v3i BasisOffset; poof(@ui_skip)

};

struct layer_settings_4
poof(@serdes @default_marshal(layer_settings))
{
  brush_layer_type Type; poof(@custom_ui(DoBrushTypePicker(Ui, Window, Element, ThisHash, UiChangeEvents)))

  noise_layer Noise; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Noise))
  shape_layer Shape; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Shape))

  world_edit_brush *Brush;
  poof(
    @ui_display_name({})
    @ui_display_condition(Element->Type == BrushLayerType_Brush)
    @custom_ui( DoBrushBrushPicker(Ui, Window, Element, ThisHash) )
  )

  //
  // Common across brush types
  //

  v3 Offset;
  v3 Rotation;

  // NOTE(Jesse): Would prefer to just have this be a u32 as normal, but I didn't
  // have a good way of feeding it to the UI layer, so it's strongly typed
  world_edit_op_flags Flags; poof(@custom_ui(DoWorldEditOpFlagsUi(Ui, Window, Element, ThisHash, UiChangeEvents, OutClickedFieldId)))

  r32 ValueBias;  poof(@ui_value_range(-1.f,  1.f))
  r32 Power = 1.f;

  world_edit_blend_mode_modifier ValueFunc;
  world_edit_blend_mode          BlendMode;

  smooth_blend_params Smoothing; poof(@ui_display_condition(Element->BlendMode == WorldEdit_Mode_SmoothUnion))

  v3i BasisOffset; poof(@ui_skip)

  world_edit_color_mode ColorMode;

  file_traversal_node ColorTextureFilePath;
  poof(
    @custom_ui(
      if (Element->ColorMode == WorldEditColorMode_Texture ||
          Element->ColorMode == WorldEditColorMode_TintedTexture )
      {
        PickColorTextureFilePath(Ui, Window, &Element->ColorTextureFilePath, ThisHash, UiChangeEvents);
      }
    )
  )

  f32 TextureScale = 1.f;
  poof(@ui_display_condition(Element->ColorMode == WorldEditColorMode_Texture || Element->ColorMode == WorldEditColorMode_TintedTexture ))

  // NOTE(Jesse): The color picker operates in HSV, so we need this to be HSV for now
  v3 HSVColor = DEFAULT_HSV_COLOR;
  poof(
    @custom_ui(
      if (Element->ColorMode == WorldEditColorMode_Color ||
          Element->ColorMode == WorldEditColorMode_TintedTexture )
      {
        DoColorPickerToggle(Ui, Window, &Element->HSVColor, False, ThisHash, UiChangeEvents);
      }
    )
  )
};

struct layer_settings_3
poof(@serdes @default_marshal(layer_settings))
{
  brush_layer_type Type; poof(@custom_ui(DoBrushTypePicker(Ui, Window, Element, ThisHash)))

  noise_layer Noise; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Noise))
  shape_layer Shape; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Shape))

  world_edit_brush *Brush;
  poof(
    @ui_display_name({})
    @ui_display_condition(Element->Type == BrushLayerType_Brush)
    @custom_ui( DoBrushBrushPicker(Ui, Window, Element, ThisHash) )
  )

  //
  // Common across brush types
  //

  v3 Offset;
  v3 Rotation;

  // TODO(Jesse): Pack into flags ..
  b8 Invert;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Invert * WorldEditOpFlag_Invert));))
  b8 Normalized;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Normalized * WorldEditOpFlag_Normalized));))
  b8 Reserved0; poof(@ui_skip @custom_marshal())
  b8 Reserved1; poof(@ui_skip @custom_marshal())

  r32 ValueBias;  poof(@ui_value_range(-1.f,  1.f))
  r32 Power = 1.f;

  world_edit_blend_mode_modifier ValueFunc;
  world_edit_blend_mode          BlendMode;

  smooth_blend_params Smoothing; // poof(@ui_display_condition(Element->BlendMode == WorldEdit_Mode_SmoothUnion))

  v3i BasisOffset; poof(@ui_skip)

  world_edit_color_mode ColorMode;

  file_traversal_node ColorTextureFilePath;
  poof(@custom_ui(PickColorTextureFilePath(Ui, Window, &Element->ColorTextureFilePath, ThisHash)))

  // NOTE(Jesse): The color picker operates in HSV, so we need this to be HSV for now
  v3 HSVColor = DEFAULT_HSV_COLOR;
  poof(
    @custom_ui(
      DoColorPickerToggle(Ui, Window, &Element->HSVColor, False, ThisHash, UiChangeEvents);
    )
  )

  b32 Disabled;
  poof( @ui_skip @custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Disabled * WorldEditOpFlag_Disabled));))
};

struct layer_settings_2
poof(@serdes @default_marshal(layer_settings))
{
  brush_layer_type Type; poof(@custom_ui(DoBrushTypePicker(Ui, Window, Element, ThisHash)))

  noise_layer Noise; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Noise))
  shape_layer Shape; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Shape))

  world_edit_brush *Brush;
  poof(
    @ui_display_name({})
    @ui_display_condition(Element->Type == BrushLayerType_Brush)
    @custom_ui( DoBrushBrushPicker(Ui, Window, Element, ThisHash) )
  )

  //
  // Common across brush types
  //

  v3 Offset;
  v3 Rotation;

  // TODO(Jesse): Pack into flags ..
  b8 Invert;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Invert * WorldEditOpFlag_Invert));))
  b8 Normalized;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Normalized * WorldEditOpFlag_Normalized));))
  b8 Reserved0; poof(@ui_skip @custom_marshal())
  b8 Reserved1; poof(@ui_skip @custom_marshal())

  r32 ValueBias;  poof(@ui_value_range(-1.f,  1.f))
  r32 Power = 1.f;

  world_edit_blend_mode_modifier ValueFunc;
  world_edit_blend_mode          BlendMode;

  smooth_blend_params Smoothing; // poof(@ui_display_condition(Element->BlendMode == WorldEdit_Mode_SmoothUnion))

  v3i BasisOffset; poof(@ui_skip)

  world_edit_color_mode ColorMode;

  // NOTE(Jesse): The color picker operates in HSV, so we need this to be HSV for now
  v3 HSVColor = DEFAULT_HSV_COLOR;
  poof(
    @custom_ui(
      DoColorPickerToggle(Ui, Window, &Element->HSVColor, False, ThisHash)
    )
  )

  b32 Disabled;
  poof( @ui_skip @custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Disabled * WorldEditOpFlag_Disabled));))
};

struct layer_settings_1
poof(@serdes @default_marshal(layer_settings))
{
  brush_layer_type Type; poof(@custom_ui(DoBrushTypePicker(Ui, Window, Element, ThisHash)))

  noise_layer Noise; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Noise))
  shape_layer Shape; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Shape))

  world_edit_brush *Brush;
  poof(
    @ui_display_name({})
    @ui_display_condition(Element->Type == BrushLayerType_Brush)
    @custom_ui( DoBrushBrushPicker(Ui, Window, Element, ThisHash) )
  )

  //
  // Common across brush types
  //

  // TODO(Jesse): Pack into flags ..
  b8 Invert;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Invert * WorldEditOpFlag_Invert));))
  b8 Normalized;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Normalized * WorldEditOpFlag_Normalized));))
  b8 Reserved0; poof(@ui_skip @custom_marshal())
  b8 Reserved1; poof(@ui_skip @custom_marshal())


  r32 ValueBias;  poof(@ui_value_range(-1.f,  1.f))
  r32 Power = 1.f;

  world_edit_blend_mode_modifier ValueFunc;
  world_edit_blend_mode          BlendMode;

  smooth_blend_params Smoothing; // poof(@ui_display_condition(Element->BlendMode == WorldEdit_Mode_SmoothUnion))

  world_edit_color_mode    ColorMode; poof(@ui_skip) // NOTE(Jesse): This is unused

  v3i BasisOffset; poof(@ui_skip)

  // NOTE(Jesse): The color picker operates in HSV, so we need this to be HSV for now
  v3 HSVColor = DEFAULT_HSV_COLOR;  poof(@custom_ui(PushColumn(Ui, CSz("Color")); DoColorPickerToggle(Ui, Window, &Element->HSVColor, False, ThisHash)))

  b32 Disabled;
  poof( @ui_skip @custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Disabled * WorldEditOpFlag_Disabled));))
};

struct layer_settings_0
poof(@serdes @default_marshal(layer_settings))
{
  brush_layer_type Type; poof(@custom_ui(DoBrushTypePicker(Ui, Window, Element, ThisHash)))

  noise_layer Noise; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Noise))
  shape_layer Shape; poof(@ui_display_name({}) @ui_display_condition(Element->Type == BrushLayerType_Shape))

  world_edit_brush *Brush;
  poof(
    @ui_display_name({})
    @ui_display_condition(Element->Type == BrushLayerType_Brush)
    @custom_ui( DoBrushBrushPicker(Ui, Window, Element, ThisHash) )
  )

  //
  // Common across brush types
  //

  // TODO(Jesse): Pack into flags ..
  b8 Invert;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Invert * WorldEditOpFlag_Invert));))
  b8 Normalized;
    poof(@custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Normalized * WorldEditOpFlag_Normalized));))
  b8 Reserved0; poof(@ui_skip @custom_marshal())
  b8 Reserved1; poof(@ui_skip @custom_marshal())

  r32 ValueBias;      poof(@ui_value_range(-1.f,  1.f))

  world_edit_blend_mode_modifier ValueFunc;
  world_edit_blend_mode          BlendMode;

  smooth_blend_params Smoothing; // poof(@ui_display_condition(Element->BlendMode == WorldEdit_Mode_SmoothUnion))

  world_edit_color_mode    ColorMode; poof(@ui_skip) // NOTE(Jesse): This is unused

  v3i BasisOffset; poof(@ui_skip)

  // NOTE(Jesse): The color picker operates in HSV, so we need this to be HSV for now
  v3 HSVColor = DEFAULT_HSV_COLOR;  poof(@custom_ui(PushColumn(Ui, CSz("Color")); DoColorPickerToggle(Ui, Window, &Element->HSVColor, False, ThisHash)))

  b32 Disabled;
  poof( @ui_skip @custom_marshal(Live->Flags = world_edit_op_flags(Live->Flags | world_edit_op_flags(Stored->Disabled * WorldEditOpFlag_Disabled));))
};

link_internal void
DoBrushBrushPicker(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash);

link_internal void
DoBrushTypePicker(renderer_2d *Ui, window_layout *Window, layer_settings *Element, umm ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents);

link_internal void
PickColorTextureFilePath(renderer_2d *Ui, window_layout *Window, file_traversal_node *Dest, umm ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents);


poof(are_equal(layer_settings))
#include <generated/are_equal$layer_settings$jFmKodDL.h>

poof(gen_constructor(layer_settings))
#include <generated/gen_constructor$layer_settings$GEerq81J.h>

struct brush_layer
poof( @do_editor_ui @serdes )
{
  layer_settings Settings; poof(@ui_display_name({}))
};




struct single_brush
{
  world_edit_blend_mode Mode;
};


struct asset_brush
{
  world_edit_blend_mode Mode;
  world_edit_blend_mode_modifier Modifier;
};





#define NameBuf_Len (256)


struct world_edit_brush
poof(@do_editor_ui @serdes)
{
  // NOTE(Jesse): This is so we can just copy the name of the brush in here and
  // not fuck around with allocating a single string when we load these in.
  char NameBuf[NameBuf_Len+1]; poof(@ui_text_box @ui_construct_as(CS))

  world_edit_blend_mode          BrushBlendMode;

  world_edit_blend_mode_modifier Modifier; poof(@ui_skip)
  smooth_blend_params Smoothing;           poof(@ui_skip)

#define MAX_BRUSH_LAYERS 16
          s32 LayerCount;
  brush_layer Layers[MAX_BRUSH_LAYERS]; poof(@array_length(Element->LayerCount))
};

link_internal u32
Hash(world_edit_brush *Brush)
{
  u32 Result = Hash(CS(Brush->NameBuf));
  return Result;
}

link_internal b32
AreEqual(world_edit_brush *Thing1, world_edit_brush *Thing2)
{
  b32 Result = StringsMatch(Thing1->NameBuf, Thing2->NameBuf);
  return Result;
}

poof(hashtable(world_edit_brush))
#include <generated/hashtable$world_edit_brush$HAsw6F58.h>

poof(maybe(world_edit_brush))
#include <generated/maybe$world_edit_brush$pOfV8ZHI.h>

poof(hashtable_get(world_edit_brush, {cs}, {NameBuf}))
#include <generated/hashtable_get$world_edit_brush.902.39996528$g7AKgFf8.h>

// NOTE(Jesse): this is an undo_record .. for instance edits we actually just
// need base_ptr_relative_edit because we change the BasePtr to a temporary
#if 0
struct edit_record
poof(@serdes @do_editor_ui)
{
  base_ptr_relative_edit UiEditRecord;
  // NOTE(Jesse): We need to keep the BasePtr around because 
  u64 BasePtr;
};
CAssert(sizeof(edit_record) == 24);

link_internal b32
AreEqual(edit_record *Thing1, edit_record *Thing2)
{
  b32 Result =
    Thing1->UiEditRecord.Datatype    == Thing2->UiEditRecord.Datatype     &&
    Thing1->UiEditRecord.LocalOffset == Thing2->UiEditRecord.LocalOffset  &&
    Thing1->BasePtr                  == Thing2->BasePtr                    ;
  return Result;
}
#endif

link_internal u64
GetCurrentValue(u64 BasePtr, base_ptr_relative_edit *ChangeRecord)
{
  u64 Result = {};

  u8 *SrcPointer = Cast(u8*, BasePtr + u64(ChangeRecord->LocalOffset));
  u8 *DestPointer = Cast(u8*, &Result);

  u32 TypeSizeInBytes = Global_TypeByteWidthTable[ChangeRecord->Datatype];
  Assert(TypeSizeInBytes > 0);
  Assert(TypeSizeInBytes <= sizeof(Result));

  CopyMemory(SrcPointer, DestPointer, TypeSizeInBytes);

  return Result;
}

link_internal void
ClearChangeFlags(base_ptr_relative_edit_block_array *Edits)
{
  IterateOver(Edits, Edit, EditIndex)
  {
    Edit->Flags &= ~BasePtrRelativeEditFlag_Changed;
  }
}

link_internal b32
HasChanges(base_ptr_relative_edit_block_array *Edits)
{
  IterateOver(Edits, Edit, EditIndex)
  {
    if (Edit->Flags & BasePtrRelativeEditFlag_Changed)
    {
      return True;
    }
  }
  return False;
}

link_internal ui_render_params
EditedParamsIfChanged(base_ptr_relative_edit_block_array *Edits, void *ValuePtr, ui_render_params *Base)
{
  ui_render_params Result = *Base;
  if (IsEdited(Edits, ValuePtr)) { Result.FStyle = &DefaultEditedStyle; }
  return Result;
}

link_internal base_ptr_relative_edit
ApplyChangeRecord(u64 BasePtr, base_ptr_relative_edit *ChangeRecord)
{
  base_ptr_relative_edit Result = {};

  u8 *SrcPointer  = Cast(u8*, &ChangeRecord->Value);
  u8 *DestPointer = Cast(u8*, BasePtr + u64(ChangeRecord->LocalOffset));

  u32 TypeSizeInBytes = Global_TypeByteWidthTable[ChangeRecord->Datatype];
  Assert(TypeSizeInBytes > 0);
  Assert(TypeSizeInBytes <= sizeof(Result));

  CopyMemory(SrcPointer, DestPointer, TypeSizeInBytes);

  return Result;
}


/* poof(block_array_h(edit_record, {32}, {})) */
/* #include <generated/block_array_h_dL2cZcvS.h> */

enum world_edit_flag
{
  WorldEditFlag_Tombstone   = (1<<0),
  WorldEditFlag_Hidden      = (1<<1), // Is the specific edit hidden
  WorldEditFlag_LayerHidden = (1<<2), // Is layer containing the edit hidden
  WorldEditFlag_Dirty       = (1<<3),
  WorldEditFlag_Selected    = (1<<4),
};

struct world_edit 
poof(@do_editor_ui @serdes @version(1) @block_array_IndexOfValue)
{
  // TODO(Jesse): Rename to Bounds?
  rect3cp Region = InvertedInfinityRectangle_rect3cp();

  world_edit_brush *Brush;
  base_ptr_relative_edit_block_array InstanceEdits;

  v3 Rotation; poof(@ui_value_range(-180.f, 180.f))

  u32 Flags; // world_edit_flag
  u32 Pad[2];
  u32 Ordinal;
};

struct world_edit_0
poof(@do_editor_ui @serdes @block_array_IndexOfValue @default_marshal(world_edit))
{
  // TODO(Jesse): Rename to Bounds?
  rect3cp Region = InvertedInfinityRectangle_rect3cp();
  world_edit_brush *Brush;

  v3 Rotation; poof(@ui_value_range(-180.f, 180.f))

  // TODO(Jese): Pack these into a Flags field
  // {
    u32 Flags; // world_edit_flag
    /* b32 Tombstone; */
    b32 Dirty; poof(@custom_marshal(SetSelected(Live, Stored->Dirty);))

    // NOTE(Jesse): Need this so we don't have to do an n^2 loop when doing
    // SelectEdit such that we can also makes
    //
    // Not my favorite, but it's also not the end of the world.
    b32 Selected; poof(@custom_marshal(SetSelected(Live, Stored->Selected);))
  // }
  u32 Ordinal;
};

typedef world_edit* world_edit_ptr;

link_internal b32
IsSelected(world_edit *Edit)
{
  b32 Result = (Edit->Flags & WorldEditFlag_Selected) == WorldEditFlag_Selected;
  return Result;
}

link_internal b32
IsDirty(world_edit *Edit)
{
  b32 Result = (Edit->Flags & WorldEditFlag_Dirty) == WorldEditFlag_Dirty;
  return Result;
}

link_internal void
ToggleSelected(world_edit *Edit)
{
  Edit->Flags ^= WorldEditFlag_Selected;
}

link_internal void
SetSelected(world_edit *Edit, b32 Value)
{
  if (Value)
  {
    Edit->Flags |= WorldEditFlag_Selected;
  }
  else
  {
    Edit->Flags &= u32(~WorldEditFlag_Selected);
  }
}

link_internal void
SetDirty(world_edit *Edit, b32 Value)
{
  if (Value)
  {
    Edit->Flags |= WorldEditFlag_Dirty;
  }
  else
  {
    Edit->Flags &= u32(~WorldEditFlag_Dirty);
  }
}

link_internal void
SetLayerHidden(world_edit *Edit, b32 Value)
{
  if (Value)
  {
    Edit->Flags |= WorldEditFlag_LayerHidden;
  }
  else
  {
    Edit->Flags &= u32(~WorldEditFlag_LayerHidden);
  }
}



poof(are_equal(world_edit))
#include <generated/are_equal$world_edit$e6NEqCgx.h>

// TODO(Jesse): Add `add_tag` to poof so we can reinstate this
//
poof(block_array(world_edit, {128}))
#include <generated/block_array$world_edit.688735882$IEQyxFuI.h>

poof(block_array(world_edit_ptr, {128}))
#include <generated/block_array$world_edit_ptr.688735882$8Kq5RgT3.h>

/* poof(add_tag(world_edit_block_array_index, block_array_IndexOfValue)) */

poof(block_array(world_edit_block_array_index, {128}))
#include <generated/block_array$world_edit_block_array_index.688735882$rAFy8VpY.h>

poof(block_array_index_of_value(world_edit_block_array_index, world_edit_block_array_index_block_array, world_edit_block_array_index_block_array_index))
#include <generated/block_array_index_of_value$world_edit_block_array_index.world_edit_block_array_index_block_array.world_edit_block_array_index_block_array_index$qVWIyUYo.h>


enum world_edit_layer_flags
{
  WorldEditLayerFlag_Collapsed = (1 << 0),
  WorldEditLayerFlag_Hidden    = (1 << 1),
};

struct world_edit_layer
poof(@serdes @version(1))
{
  char NameBuf[NameBuf_Len+1]; poof(@ui_text_box @ui_construct_as(CS))

  // NOTE(Jesse): Array of indices into the world_edit block array
  world_edit_block_array_index_block_array EditIndices;

  u32 Flags; // world_edit_layer_flags
};
poof(block_array(world_edit_layer, {128}))
#include <generated/block_array$world_edit_layer.688735882$iY6N24uI.h>

link_internal b32
IsHidden(world_edit_layer *Layer)
{
  b32 Result = (Layer->Flags & WorldEditLayerFlag_Hidden) != 0;
  return Result;
}

link_internal b32
IsCollapsed(world_edit_layer *Layer)
{
  b32 Result = (Layer->Flags & WorldEditLayerFlag_Collapsed) != 0;
  return Result;
}

link_internal b32
IsHidden(world_edit *Edit)
{
  b32 Result  = (Edit->Flags & WorldEditFlag_Hidden) != 0;
      Result |= (Edit->Flags & WorldEditFlag_LayerHidden) != 0;
  return Result;
}

link_internal b32
IsWorldEditHidden(world_edit *Edit)
{
  b32 Result = IsHidden(Edit);
  return Result;
}


link_internal b32
IsLayerHidden(brush_layer *Layer)
{
  b32 Result = (Layer->Settings.Flags & WorldEditOpFlag_Disabled) != 0;
  return Result;
}




struct world_edit_layer_0
poof(@serdes @default_marshal(world_edit_layer))
{
  char NameBuf[NameBuf_Len+1]; poof(@ui_text_box @ui_construct_as(CS))
  world_edit_block_array_index_block_array EditIndices;
};


enum prefab_spawn_callback
poof(@do_editor_ui)
{
  PrefabSpawnCallback_None poof(@spawn_callback_skip),

  poof(
    for_datatypes(func)  @code_fragment
    func (func_t)
    {
      func_t.has_tag(prefab_spawn_callback)?
      {
        PrefabSpawnCallback_(func_t.name),
      }
    }
  )
#include <generated/poof_builtin.for_datatypes$$iTMDlDcu.h>
};

poof(string_and_value_tables(prefab_spawn_callback))
#include <generated/string_and_value_tables$prefab_spawn_callback$l180WQDZ.h>

struct prefab
poof(@serdes @do_editor_ui)
{
  cs Name; poof(@ui_skip)
  world_edit_paged_list Edits;

  prefab_spawn_callback SpawnCallback;
  poof(
    @serdes_as(cs)
    @serialize_as(ToString)
    @deserialize_as(PrefabSpawnCallback)
  )
};

link_internal b32
AreEqual(prefab *E0, prefab *E1)
{
  return AreEqual(E0->Name, E1->Name);
}

link_internal u32
Hash(prefab *E0)
{
  return Hash(E0->Name);
}

typedef prefab* prefab_ptr;

poof(hashtable(prefab))
#include <generated/hashtable$prefab$dsI08MID.h>

poof(maybe(prefab_ptr))
#include <generated/maybe$prefab_ptr$KQHbmU1c.h>

poof(hashtable_get_ptr(prefab, {cs}, {Name}))
#include <generated/hashtable_get_ptr$prefab.902.689333910$lStB8sS4.h>

link_internal void
poof(@prefab_spawn_callback)
DefaultPrefabSpawnCallback(prefab *Prefab, cp SpawnPoint, rect3cp PrefabAABB)
{
  Info("SpawningPrefab!");
}

link_internal void
DispatchPrefabSpawnCallback(prefab_spawn_callback SpawnCallbackType, prefab *Prefab, cp SpawnPoint, rect3cp PrefabAABB)
{
  switch(SpawnCallbackType)
  {
    case PrefabSpawnCallback_None: {} break;
    poof(
      func (prefab_spawn_callback enum_t) @code_fragment
      {
        enum_t.map(enum_v)
        {
          enum_v.has_tag(spawn_callback_skip)?
          {
          }
          {
            case enum_v.name: { enum_v.name.strip_all_prefix.to_capital_case(Prefab, SpawnPoint, PrefabAABB); } break; 
          }
        }
      }
    )
#include <generated/poof_func.anonymous$prefab_spawn_callback$VggDB0tr.h>

  }
}
// NOTE(Jesse): This isn't really meant to be used outside the the level_editor
// I just packed all the things together such that it's a bit more obvious
// they're all for doing the selection
struct selection_region poof(@do_editor_ui)
{
  u32 Clicks;

  // NOTE(Jesse): We need to save the first point we clicked such that we can
  // synthetically construct the region and construct it while we're clicking
  // on a second point.  The problem without this Base point is that we don't
  // know if the point we clicked is the min or the max of the current box.
  // There's probably a way to get around having this Base point, but it's not
  // really a big deal.
  cp Base;

  rect3cp Region     = InvertedInfinityRectangle_rect3cp();

  v3 Diff;           // When Changed is set, this should be nonzero.
  b32 InitialSelect; // Set when we go from a partial selection state -> fully selected

  selection_modification_mode  ModMode;
  selection_modification_state ModState;
};

#pragma pack(push, 1)
struct world_edit_op
{
  // NOTE(Jesse): Make sure this is 16-byte aligned
  m4 RotTransform;

  s32 BrushType;
  s32 SubType;

  // Common Params
  s32 BlendMode;
  s32 ColorMode; // enum world_edit_color_mode
  s32 ValueModifiers;
  r32 ValueBias;
  f32 Pad0;
  s32 Pad00;

  v3 RGBColor;
  u32 _ColorTextureUnit; // retired

  // Bindless texture handle for sampling
  u64 ColorTextureHandle;
  r32 TextureScale;

  // Padding to maintain 16-byte alignment
  u32 Pad_TextureHandle;

  // Shape Params
  r32 Hollow;
  r32 Rounding;
  s32 Pad0000;
  s32 Pad00000;

   v3 Stretch;
  f32 Radius;

   v3 Repeat;
  r32 Pad1;

  // Noise Params
   v3 Period;
  f32 Threshold;

  f32 Power;
  u32 Flags; // world_edit_op_flags
  f32 Pad3;
  f32 Pad4;

   v3 ChannelMask;
  f32 Pad_ChannelMask;

   v3 BasisOffset;
  f32 Pad7;

  // Specific Params

  // Rect
  v3 RectDim;
  f32 Pad8;

  // Sphere
  v3 EditRelativeSphereCenter;

  // Cylinder
  f32 Height;

  // Plane
   v3 PlaneNormal;
  f32 Planed;
  f32 PlaneRadius;

  // Torus
  f32 MinorRadius;

  // Voronoi / Rect Lattice
  f32 Squareness; // 0 == not square, 1 == square
  f32 Pad9;

  // Per-edit params, repeated on every layer of the edit.
  v3 ChunkRelEditMin;
  s32 BrushBlendMode;

  v3 ChunkRelEditMax;
  s32 EditFlags; // world_edit_op_edit_flags

  // Original edit bounds for sampling; ChunkRelEditMin/Max are the expanded clip bounds.
  v3 ChunkRelShapeMin;
  f32 Pad_ShapeMin;

  v3 ChunkRelShapeMax;
  f32 Pad_ShapeMax;
};

enum world_edit_op_edit_flags
{
  WorldEditOpEditFlag_FirstLayer = (1<<0),
  WorldEditOpEditFlag_LastLayer  = (1<<1),
};

// Mirrors chunk_edit_range in world_edit.fragmentshader
struct world_edit_chunk_range
{
  s32 OpStart;
  s32 OpEnd; // exclusive
};
#pragma pack(pop)

struct level_editor
poof(@do_editor_ui)
{
  // TODO(Jesse): Heap doesn't get reset on hard/soft reset.. how do we handle that?
  heap_allocator  Heap;
    memory_arena *Memory;

  ui_editor_tool SelectedTool;
  brush_window_mode BrushWindowMode;

  v3 StampBasis;
  selection_region Selection;

  asset_thumbnail_block_array AssetThumbnails;

  // Used for naming layers during NewLayer
  u32 NextLayerIndex;

  world_edit_layer_block_array       Layers;
  world_edit_layer_block_array_index SelectedLayerIndex = {INVALID_BLOCK_ARRAY_INDEX};

  world_edit_block_array                   Edits;
  world_edit_block_array_index_block_array SelectedEditIndices;

  world_edit                   *HotEdit;      // Hovered, either in the viewport or in the list of edits
  world_edit_block_array_index  HotEditIndex;

  // Index into `world_edit_block_array Edits`
  // Edit to show instance details in the Brush window
  world_edit_block_array_index  EditInstanceDetailsIndex = {INVALID_BLOCK_ARRAY_INDEX};

  /* edit_record_block_array EditBuffer; */


  // TODO(Jesse): This is a stupid form of stoarge.  We don't ever look anything
  // up, we just keep pointers into it.  Change to a paged-array and store the
  // indices such that we save space when doing serialize/deserialize;
  world_edit_brush_hashtable  LoadedBrushes;
  world_edit_brush           *CurrentBrush;
  s32 CurrentBrush_SelectedLayerIndex;
  b32 CurrentBrushDirty;

  prefab_hashtable  Prefabs;
  prefab           *SelectedPrefab;
};


link_internal b32
SelectionComplete(u32 SelectionClicks)
{
  return SelectionClicks == 2;
}


link_internal b32
SelectionIncomplete(u32 SelectionClicks)
{
  return !SelectionComplete(SelectionClicks);
}

link_internal void
ResetSelection(level_editor *Editor)
{
  Editor->Selection = {};
}

link_internal void
ResetSelectionIfIncomplete(level_editor *Editor)
{
  if (SelectionIncomplete(Editor->Selection.Clicks)) { ResetSelection(Editor); }
}

link_internal rect3
GetSelectionRect(world *World, level_editor *Editor)
{
  v3 SelectionMinP = GetSimSpaceP(World, Editor->Selection.Region.Min);
  v3 SelectionMaxP = GetSimSpaceP(World, Editor->Selection.Region.Max);

  rect3 Result = RectMinMax(SelectionMinP, SelectionMaxP);
  return Result;
}

link_internal v3i
GetSelectionDim(world *World, level_editor *Editor)
{
  v3 SelectionMinP = GetSimSpaceP(World, Editor->Selection.Region.Min);
  v3 SelectionMaxP = GetSimSpaceP(World, Editor->Selection.Region.Max);

  v3i Result = V3i(SelectionMaxP - SelectionMinP);
  return Result;
}

link_internal shape_axis
ComputeShapeAxisFromEditDim(v3 Dim)
{
  shape_axis Result = ShapeAxis_Count;

  f32 MaxAxisValue = Max(Max(Dim.x, Dim.y), Dim.z);
  if (MaxAxisValue == Dim.x) { Result = ShapeAxis_PosX; }
  if (MaxAxisValue == Dim.y) { Result = ShapeAxis_PosY; }
  if (MaxAxisValue == Dim.z) { Result = ShapeAxis_PosZ; }

  Assert(Result != ShapeAxis_Count);

  return Result;
}

link_internal world_edit_selection_mode
ComputeSelectionMode(hotkey_settings *Hotkeys)
{
  world_edit_selection_mode SelectionMode = {};

  // Intentionally an el-if chain from most specific, to least.  What's the alternative?
  //
  //
  if ( ChordPressed(&Hotkeys->ResizeSelection_AllAxies) )
  /* if (Hotkeys->Shift->Pressed && Hotkeys->Ctrl->Pressed && Hotkeys->Alt->Pressed) */
  {
    SelectionMode = SelectionMode_ResizeAllAxies;
  }
  else if ( ChordPressed(&Hotkeys->ResizeSelection_BothLinearAxies) )
  /* else if ( Hotkeys->Shift->Pressed && Hotkeys->Ctrl->Pressed) */
  {
    SelectionMode = SelectionMode_ResizeBothLinearAxies;
  }
  else if ( ChordPressed(&Hotkeys->TranslateSelection_Linear) )
  /* else if (Hotkeys->Alt->Pressed && Hotkeys->Ctrl->Pressed) */
  {
    SelectionMode = SelectionMode_TranslateLinear;
  }
  else if ( ChordPressed(&Hotkeys->ResizeSelection_SingleLinearAxis) )
  /* else if (Hotkeys->Shift->Pressed) */
  {
    SelectionMode = SelectionMode_ResizeSingleLinearAxis;
  }
  else if ( ChordPressed(&Hotkeys->TranslateSelection_Planar) )
  /* else if (Hotkeys->Alt->Pressed) */
  {
    SelectionMode =  SelectionMode_TranslatePlanar;
  }

  return SelectionMode;
}

link_internal f32
GetSelectionThicknessForDistance(f32 Distance)
{
  f32 Result = Clamp(0.25f, Distance / 3000.f, 12.f);
  return Result;
}

link_internal world_edit_layer *
GetOrCreateLayer(level_editor *Editor, cs Name);

link_internal world_edit_layer *
TryGetSelectedLayer(level_editor *Editor)
{
  world_edit_layer *Result = TryGetPtr(&Editor->Layers, Editor->SelectedLayerIndex);
  return Result;
}

link_internal b32
HasThresholdModifier(layer_settings *Element)
{
  b32 Result = False; //(Element->ValueFunc & WorldEdit_ValueModifier_Threshold);
  return Result;
}

link_internal b32
HardResetEditor(level_editor *Editor);

link_internal v3
GetHotVoxelForEditMode(engine_resources *Engine, world_edit_blend_mode WorldEditMode);

link_internal v3
GetHotVoxelForFlood(engine_resources *Engine, world_edit_blend_mode WorldEditMode, world_edit_blend_mode_modifier Modifier);

link_internal void
ColorPickerModal(engine_resources *Engine, ui_id ModalId, v3 *HSVDest, b32 ShowColorSwatch = True);

link_internal void
DoColorPicker(renderer_2d *Ui, window_layout *Window, v3 *HSVDest, b32 ShowColorSwatch, u32 ParentHash);

link_internal void
DoColorPickerToggle(renderer_2d *Ui, window_layout *Window, v3 *HSVDest, b32 ShowColorSwatch, u32 ParentHash, base_ptr_relative_edit_block_array *UiChangeEvents = 0);

link_internal sort_key_buffer
GetEditsSortedByOrdianl(world_edit_block_array *Edits, memory_arena *TempMem);

link_internal void
ReapplyEditsUsingBrush(engine_resources *Engine, world_edit_brush *Brush);

link_internal world_edit_op
WorldEditOpForBrushLayer( brush_layer *Layer, aabb SimBounds, v3 ParentRotation, v3i ChunkWorldP, texture *OutTex, b32 *TexturePending);

link_internal void
ApplyInstanceEdits(world_edit_brush *Brush, base_ptr_relative_edit_block_array *Edits);

link_internal void
ApplyEditToOctree(engine_resources *Engine, world_edit *Edit, memory_arena *TempMemory);

link_internal rect3cp
GetWorldEditGatherBounds(world *World, world_edit *Edit, rect3cp Region);

link_internal void
ReapplyEditToOctree(engine_resources *Engine, world_edit *Edit, memory_arena *TempMemory);

link_internal aabb
ComputeEditBoundsFromLayerTransforms( brush_layer *Layer, rect3cp  EditBounds, v3  ParentRotation, v3i  ChunkWorldP );

link_internal b32
LayerContainsEdit(level_editor *Editor, world_edit_layer *Layer, world_edit *Edit);

link_internal void
SetLayerVisibilityForEdit(world_edit *Edit, world_edit_layer *Layer);
