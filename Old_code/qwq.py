# -*- coding: utf-8 -*-
"""
脚本名称: RiverNetworkAnalysis.py
作者: Gemini (AI)
日期: 2025年12月
描述: 地貌学实验三：流域水文特征提取、河网提取及指标计算。
环境: ArcGIS Desktop (ArcMap) 10.x (Python 2.7)
"""

import arcpy
from arcpy import env
from arcpy.sa import *
import os
import sys

# --- I. 用户输入参数配置 ---

# 原始 DEM 路径 (注意使用 r"路径" 避免转义字符问题)
# >>> 请替换为您的实际 DEM 路径 <<<
DEM_RASTER = r"D:\GIS_Data\DaduRiver\DaduRiver_DEM.tif" 

# 研究区（小流域）边界要素类 (Shapefile 或 GDB Feature Class)
# >>> 请替换为您的实际流域边界路径 <<<
BASIN_BOUNDARY = r"D:\GIS_Data\DaduRiver\StudyArea_Basin.shp" 

# 工作目录 (所有输出数据和中间结果的保存位置)
# >>> 请替换为您的实际工作目录 <<<
WORKING_DIRECTORY = r"D:\ArcGIS_Analysis\Experiment_3" 

# 预设的测试阈值 (集水栅格单元数)，用于帮助确定变点
TEST_THRESHOLDS = [100, 300, 500, 1000, 2000, 5000] 

# >>> 最佳阈值设置 (请在分析测试结果后手动修改) <<<
# 默认为 500，运行后请根据均值变点分析结果修改此值!
BEST_THRESHOLD = 500 

# ----------------------------------------------------------------------

def SetupEnvironment(working_dir):
    """设置工作空间和创建地理数据库"""
    print("--- 1. 设置工作空间 ---")
    
    # 允许中文路径和文件名
    # Python 2.7 中路径编码处理
    # working_dir = working_dir.decode(sys.getfilesystemencoding())
    
    if not os.path.exists(working_dir):
        os.makedirs(working_dir)
    
    # 定义临时地理数据库路径
    scratch_gdb = os.path.join(working_dir, "ScratchData.gdb")
    
    env.workspace = working_dir
    if not arcpy.Exists(scratch_gdb):
        arcpy.CreateFileGDB_management(os.path.dirname(scratch_gdb), os.path.basename(scratch_gdb))
    env.scratchWorkspace = scratch_gdb
    env.overwriteOutput = True 
    
    print("工作空间已设置为: {}".format(env.workspace))
    return scratch_gdb

def HydrologicalPreprocessing(dem_path, scratch_gdb):
    """
    水文预处理: 填充、流向、流量计算 (对应实验内容 3(1) 部分)
    注意: 假定输入的 DEM 已经是裁剪后的研究区 DEM。
    """
    print("\n--- 2. 水文预处理: 填充、流向、流量计算 ---")
    
    # 定义输出栅格名称
    fill_raster = os.path.join(scratch_gdb, "FillDEM")
    fdr_raster = os.path.join(scratch_gdb, "Fdr")
    fac_raster = os.path.join(scratch_gdb, "Fac")

    # 1. 填充 (Fill) - 移除洼地
    print("  > 正在执行: 填充 DEM (Fill)...")
    outFill = Fill(dem_path)
    outFill.save(fill_raster)

    # 2. 流向 (Flow Direction)
    print("  > 正在执行: 计算流向 (Flow Direction)...")
    outFdr = FlowDirection(fill_raster, "NORMAL") # D8 算法
    outFdr.save(fdr_raster)

    # 3. 流量/集水面积 (Flow Accumulation) - **核心输出**
    print("  > 正在执行: 计算流量/集水面积 (Flow Accumulation)...")
    outFac = FlowAccumulation(fdr_raster)
    outFac.save(fac_raster)
    
    # 4. 盆域分析和提取流域边界 (对应实验内容 3(1) 的流域提取)
    print("  > 正在提取盆域 (Basin) ...")
    basin_raster = os.path.join(scratch_gdb, "BasinRaster")
    outBasin = Basin(fdr_raster)
    outBasin.save(basin_raster)
    
    # 栅格转矢量面
    basin_polygon = os.path.join(env.workspace, "Basin_Boundary_Extracted")
    arcpy.RasterToPolygon_conversion(basin_raster, basin_polygon, "NO_SIMPLIFY", "VALUE")
    print("    - 流域边界矢量已保存至: {}".format(basin_polygon))
    
    print("预处理完成。")
    return fdr_raster, fac_raster

def DetermineThreshold(fac_raster, fdr_raster, thresholds, scratch_gdb):
    """
    确定集水面积阈值：测试并打印河网长度，供用户进行均值变点分析。
    """
    print("\n--- 3. 确定最佳集水面积阈值 (测试运行) ---")
    
    # 获取栅格大小（用于参考）
    cell_size = arcpy.GetRasterProperties_management(fac_raster, "CELLSIZEX").getOutput(0)
    print("  > 栅格单元大小 (X): {} (用于转换阈值)".format(cell_size))
    
    # 存储结果供用户参考
    results = {}
    
    for threshold in thresholds:
        try:
            print("  > 正在测试阈值: {} (单元)".format(threshold))
            
            # 1. 提取河网 (Raster Calculator: FlowAccumulation > threshold)
            out_stream_raster = Con(Raster(fac_raster) > threshold, 1)
            temp_stream_raster = os.path.join(scratch_gdb, "stream_{}".format(threshold))
            out_stream_raster.save(temp_stream_raster)
            
            # 2. 转换为线 (Stream to Feature)
            temp_stream_line = os.path.join(scratch_gdb, "line_{}".format(threshold))
            arcpy.sa.StreamToFeature(temp_stream_raster, fdr_raster, temp_stream_line, "NO_SIMPLIFY")
            
            # 3. 计算河网总长度
            total_length = 0
            # 确保投影单位是线性的
            length_unit = arcpy.Describe(temp_stream_line).spatialReference.linearUnitName
            with arcpy.da.SearchCursor(temp_stream_line, ["SHAPE@LENGTH"]) as cursor:
                total_length = sum(row[0] for row in cursor)
                
            results[threshold] = total_length
            print("    - 提取的河网总长度: {:.2f} {}".format(total_length, length_unit))
            
            # 清理临时数据
            arcpy.Delete_management(temp_stream_raster)
            arcpy.Delete_management(temp_stream_line)
            
        except Exception as e:
            print("    - 警告: 阈值 {} 测试失败. {}".format(threshold, str(e)))

    print("\n==============================================")
    print("测试结果 (阈值[单元数]: 总长度):")
    for k, v in sorted(results.items()):
        print("  {}: {:.2f}".format(k, v))
    print("==============================================")
    print("请根据上述结果变化，确定最佳阈值 $T_{best}$，并修改脚本中的 BEST_THRESHOLD 变量。")
    
def ExtractRiverNetwork(fdr_raster, fac_raster, best_threshold, scratch_gdb):
    """利用最佳阈值提取河网、矢量化并提取主河道 (对应实验内容 3(2))"""
    print("\n--- 4. 使用最佳阈值 {} 提取河网 ---".format(best_threshold))
    
    # 输出路径
    stream_raster = os.path.join(scratch_gdb, "StreamRaster")
    stream_line_vec = os.path.join(env.workspace, "RiverNetwork_Vector")
    river_order_raster = os.path.join(scratch_gdb, "RiverOrder")
    
    # 1. 提取河网 (Raster Calculator)
    print("  > 正在提取河网栅格...")
    out_stream = Con(Raster(fac_raster) > best_threshold, 1)
    out_stream.save(stream_raster)
    
    # 2. 河网矢量化 (Stream to Feature)
    print("  > 正在进行河网矢量化...")
    arcpy.sa.StreamToFeature(stream_raster, fdr_raster, stream_line_vec, "NO_SIMPLIFY")
    print("    - 河网矢量要素类已创建: {}".format(stream_line_vec))
    
    # 3. 计算河流等级 (Stream Order) - Strahler 法
    print("  > 正在计算河流等级 (Strahler)...")
    out_order = StreamOrder(stream_raster, fdr_raster, "STRAHLER")
    out_order.save(river_order_raster)
    
    # 4. 提取主河道 (主河道定义为 Strahler 等级 >= 5)
    main_river_line = os.path.join(env.workspace, "MainRiver_Vector")
    print("  > 正在提取主河道 (等级 >= 5)...")
    
    # 将分级后的栅格转换为线，并添加等级属性
    temp_ordered_line = os.path.join(scratch_gdb, "temp_order_line")
    arcpy.sa.StreamToFeature(river_order_raster, fdr_raster, temp_ordered_line, "NO_SIMPLIFY")
    
    # 根据 "GRID_CODE" (即河流等级) 进行选择
    where_clause = "GRID_CODE >= 5" 
    arcpy.Select_analysis(temp_ordered_line, main_river_line, where_clause)
    arcpy.Delete_management(temp_ordered_line)
    print("    - 主河道要素类已创建: {}".format(main_river_line))
    
    return stream_line_vec, main_river_line

def CalculateNetworkMetrics(basin_boundary, stream_line_vec, main_river_line):
    """计算流域面积、河网密度和分水岭长度 (对应实验内容 3(2))"""
    print("\n--- 5. 计算河网指标 ---")
    
    # 1. 计算流域总面积
    print("  > 正在计算流域面积...")
    
    # 确保要素在投影坐标系中
    if arcpy.Describe(basin_boundary).spatialReference.type == "Geographic":
        print("警告: 流域边界位于地理坐标系，面积计算可能不准确。建议投影到投影坐标系。")
        
    # 计算几何属性 (AREA)
    arcpy.AddField_management(basin_boundary, "Area_Unit", "DOUBLE")
    arcpy.CalculateGeometryAttributes_management(basin_boundary, 
                                                 [["Area_Unit", "AREA"]], 
                                                 "",
                                                 "", 
                                                 arcpy.Describe(basin_boundary).spatialReference)
    
    total_basin_area = 0
    with arcpy.da.SearchCursor(basin_boundary, ["Area_Unit"]) as cursor:
        total_basin_area = sum(row[0] for row in cursor)
    
    if total_basin_area == 0:
        print("致命错误: 无法计算流域面积，指标计算中止。")
        return
        
    area_unit_name = arcpy.Describe(basin_boundary).spatialReference.areaUnitName
    print("    - 流域总面积: {:.2f} ({})".format(total_basin_area, area_unit_name))
    
    # 2. 计算河网总长度
    total_river_length = 0
    length_unit_name = arcpy.Describe(stream_line_vec).spatialReference.linearUnitName
    
    if arcpy.Exists(stream_line_vec):
        print("  > 正在计算河网总长度...")
        with arcpy.da.SearchCursor(stream_line_vec, ["SHAPE@LENGTH"]) as cursor:
            total_river_length = sum(row[0] for row in cursor)
        print("    - 河网总长度: {:.2f} ({})".format(total_river_length, length_unit_name))
        
        # 3. 计算河网密度 (River Network Density)
        river_density = total_river_length / total_basin_area
        print("  > 河网密度 (River Density) = 总河长 / 流域面积")
        print("    - 结果: {:.4f} ({} / {})".format(river_density, length_unit_name, area_unit_name))
    else:
        print("警告: 河网矢量文件不存在，跳过河长和密度计算。")

    # 4. 计算分水岭长度 (流域边界周长)
    print("  > 正在计算分水岭长度 (流域边界周长)...")
    arcpy.AddField_management(basin_boundary, "Perimeter", "DOUBLE")
    arcpy.CalculateGeometryAttributes_management(basin_boundary, 
                                                 [["Perimeter", "PERIMETER"]], 
                                                 "", 
                                                 "", 
                                                 arcpy.Describe(basin_boundary).spatialReference)

    total_perimeter = 0
    with arcpy.da.SearchCursor(basin_boundary, ["Perimeter"]) as cursor:
        total_perimeter = sum(row[0] for row in cursor)
    print("    - 分水岭总长度: {:.2f} ({})".format(total_perimeter, length_unit_name))
    
def main():
    """主程序执行入口"""
    print("==================================================")
    print("           ⛰️  流域与河网地貌分析启动 💧           ")
    print("==================================================")
    
    # 检查输入数据是否存在
    if not arcpy.Exists(DEM_RASTER) or not arcpy.Exists(BASIN_BOUNDARY):
        print("\nFATAL ERROR: 请检查脚本开头的 DEM_RASTER 和 BASIN_BOUNDARY 路径是否正确!")
        return

    try:
        # 1. 设置环境和创建地理数据库
        scratch_gdb = SetupEnvironment(WORKING_DIRECTORY)
        
        # 2. 水文预处理
        fdr_raster, fac_raster = HydrologicalPreprocessing(DEM_RASTER, scratch_gdb)
        
        # 3. 确定阈值（测试运行）
        DetermineThreshold(fac_raster, fdr_raster, TEST_THRESHOLDS, scratch_gdb)
        
        print("\n✅ 选定最佳阈值: {} (集水栅格单元数)".format(BEST_THRESHOLD))

        # 4. 提取河网、矢量化和提取主河道
        river_net_vec, main_river_vec = ExtractRiverNetwork(fdr_raster, fac_raster, BEST_THRESHOLD, scratch_gdb)
        
        # 5. 计算指标
        CalculateNetworkMetrics(BASIN_BOUNDARY, river_net_vec, main_river_vec)
        
        print("\n==================================================")
        print("🎉 流域河网分析全部完成。所有输出数据保存在: \n{}".format(WORKING_DIRECTORY))
        print("==================================================")

    except arcpy.ExecuteError:
        print("\n!!! ArcPy 执行错误 !!!")
        # 打印地理处理工具的详细错误信息
        print(arcpy.GetMessages(2))
    except Exception as e:
        print("\n!!! 脚本运行时发生未知错误 !!!")
        # 打印其他 Python 错误信息
        print("错误信息: {}".format(str(e)))
        
# 确保 Spatial Analyst 扩展被签出并在脚本结束后被签入
if __name__ == "__main__":
    if arcpy.CheckExtension("Spatial") == "Available":
        arcpy.CheckOutExtension("Spatial")
        try:
            main()
        except Exception as e:
            # 捕获所有未被 main() 内部捕获的错误
            print("脚本运行时发生外部错误: {}".format(str(e)))
        finally:
            arcpy.CheckInExtension("Spatial")
    else:
        print("\n致命错误: 找不到或未授权 Spatial Analyst 扩展。请在 ArcMap 中启用。")