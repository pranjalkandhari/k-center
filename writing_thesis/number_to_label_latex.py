import re

def replace_numeric_refs_with_labels(latex_string: str, index_to_label: dict) -> str:
    """
    Replace occurrences of \\ref{<number>} in the LaTeX string with
    \\ref{<label>} using the provided index_to_label mapping.

    Example:
        index_to_label = {4: 'fig:foo'}
        'Figure~\\ref{4} shows...' -> 'Figure~\\ref{fig:foo} shows...'
    """

    # pattern matches \ref{4}, \ref{123}, etc.
    pattern = r'\\ref\{(\d+)\}'

    def repl(match: re.Match) -> str:
        num_str = match.group(1)
        num = int(num_str)
        if num in index_to_label:
            label = index_to_label[num]
            return r'\ref{' + label + '}'
        else:
            # If there's no mapping for this number, keep it as-is
            return match.group(0)

    return re.sub(pattern, repl, latex_string)


# ------------- Example Usage -------------

index_to_label_dict = {
    4: 'fig:max_size_all_files:max_dist_vs_max_size_incremental_setting', 
    5: 'fig:max_size_all_files:max_dist_vs_max_size_decremental_setting', 
    6: 'fig:max_size_all_files_K500:max_dist_vs_max_size_incremental_setting_K_500', 
    7: 'fig:max_size_all_files_K500:max_dist_vs_max_size_decremental_setting_K_500', 
    8: 'fig:max_size_big_files:max_dist_vs_max_size_incremental_setting', 
    9: 'fig:max_size_big_files:max_dist_vs_max_size_decremental_setting', 
    10: 'fig:max_size_all_files:time_ms_vs_max_size_incremental_setting', 
    11: 'fig:max_size_all_files:time_ms_vs_max_size_decremental_setting', 
    12: 'fig:max_size_all_files_K500:time_ms_vs_max_size_incremental_setting_K_500', 
    13: 'fig:max_size_all_files_K500:time_ms_vs_max_size_decremental_setting_K_500', 
    14: 'fig:max_size_big_files:time_ms_vs_max_size_incremental_setting', 
    15: 'fig:max_size_big_files:time_ms_vs_max_size_decremental_setting', 
    16: 'fig:all_size_all_files:time_ms_vs_size_incremental_setting', 
    17: 'fig:all_size_all_files:time_ms_vs_size_decremental_setting', 
    18: 'fig:all_size_big_files:time_ms_vs_size_incremental_setting', 
    19: 'fig:all_size_big_files:time_ms_vs_size_decremental_setting'
}

latex_code_wrong = r"""

In Figure~\ref{19}, we again observe spikes in the Decremental Heuristic algorithm exactly at the graph sizes present in the data set. This occurs because, during the first update, it is necessary to construct all 
\[
\log_{1+\varepsilon/2}(nW)
\]
distance-scale sets, which leads to a higher initial computational overhead.

"""

latex_fixed = replace_numeric_refs_with_labels(latex_code_wrong, index_to_label_dict)

print(latex_fixed)
