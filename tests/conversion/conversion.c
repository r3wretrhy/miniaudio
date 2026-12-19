#define MA_NO_THREADING
#define MA_NO_DEVICE_IO
#include "../common/common.c"

ma_result init_data_converter(ma_uint32 rateIn, ma_uint32 rateOut, ma_resample_algorithm algorithm, ma_data_converter* pDataConverter)
{
    ma_result result;
    ma_data_converter_config config;

    config = ma_data_converter_config_init(ma_format_s16, ma_format_s16, 1, 1, rateIn, rateOut);
    config.resampling.algorithm = algorithm;

    result = ma_data_converter_init(&config, NULL, pDataConverter);
    if (result != MA_SUCCESS) {
        return result;
    }

    return MA_SUCCESS;
}

#if 0
ma_result test_data_converter__passthrough()
{
    /*
    Notes:
      - The isPassthrough flag should be set to true. Both the positive and negative cases need to be tested.
      - ma_data_converter_set_rate() should fail with MA_INVALID_OPERATION.
      - The output should be identical to the input.
    */
    printf("Passthrough\n");

    

    return MA_SUCCESS;
}
#endif

ma_result test_data_converter__resampling_expected_output_fixed_interval(ma_data_converter* pDataConverter, ma_uint64 frameCountPerIteration)
{
    ma_result result = MA_SUCCESS;
    ma_int16 input[4096];
    ma_int16 i;

    MA_ASSERT(frameCountPerIteration < ma_countof(input));

    /* Fill the input buffer with sequential numbers so we can get an idea on the state of things. Useful for inspecting the linear backend in particular. */
    for (i = 0; i < (ma_int16)ma_countof(input); i += 1) {
        input[i] = i;
    }

    for (i = 0; i < (ma_int16)ma_countof(input); i += (ma_int16)frameCountPerIteration) {
        ma_int16 output[4096];
        ma_uint64 outputFrameCount;
        ma_uint64 inputFrameCount;
        ma_uint64 expectedOutputFrameCount;

        /* We retrieve the required number of input frames for the specified number of output frames, and then compare with what we actually get when reading. */
        ma_data_converter_get_expected_output_frame_count(pDataConverter, frameCountPerIteration, &expectedOutputFrameCount);

        outputFrameCount = ma_countof(output);
        inputFrameCount = frameCountPerIteration;
        result = ma_data_converter_process_pcm_frames(pDataConverter, input, &inputFrameCount, output, &outputFrameCount);
        if (result != MA_SUCCESS) {
            printf("Failed to process frames.");
            break;
        }

        if (outputFrameCount != expectedOutputFrameCount) {
            printf("ERROR: Predicted vs actual output count mismatch: predicted=%d, actual=%d\n", (int)expectedOutputFrameCount, (int)outputFrameCount);
            result = MA_ERROR;
        }
    }

    if (result != MA_SUCCESS) {
        printf("FAILED\n");
    } else {
        printf("PASSED\n");
    }

    return result;
}

ma_result test_data_converter__resampling_expected_output_by_algorithm_and_rate_fixed_interval(ma_resample_algorithm algorithm, ma_uint32 rateIn, ma_uint32 rateOut, ma_uint64 frameCountPerIteration)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;
    ma_data_converter converter;

    result = init_data_converter(rateIn, rateOut, algorithm, &converter);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_expected_output_fixed_interval(&converter, frameCountPerIteration);

    ma_data_converter_uninit(&converter, NULL);

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}

ma_result test_data_converter__resampling_expected_output_by_algorithm_fixed_interval(ma_resample_algorithm algorithm, ma_uint64 frameCountPerIteration)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    result = test_data_converter__resampling_expected_output_by_algorithm_and_rate_fixed_interval(algorithm, 44100, 48000, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_expected_output_by_algorithm_and_rate_fixed_interval(algorithm, 48000, 44100, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    
    result = test_data_converter__resampling_expected_output_by_algorithm_and_rate_fixed_interval(algorithm, 44100, 192000, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_expected_output_by_algorithm_and_rate_fixed_interval(algorithm, 192000, 44100, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}

ma_result test_data_converter__resampling_expected_output_by_algorithm(ma_resample_algorithm algorithm)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    result = test_data_converter__resampling_expected_output_by_algorithm_fixed_interval(algorithm, 1);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_expected_output_by_algorithm_fixed_interval(algorithm, 16);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_expected_output_by_algorithm_fixed_interval(algorithm, 127);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }
    
    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}

ma_result test_data_converter__resampling_expected_output(void)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    printf("Linear\n");
    result = test_data_converter__resampling_expected_output_by_algorithm(ma_resample_algorithm_linear);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}


ma_result test_data_converter__resampling_required_input_fixed_interval(ma_data_converter* pDataConverter, ma_uint64 frameCountPerIteration)
{
    ma_result result = MA_SUCCESS;
    ma_int16 input[4096];
    ma_int16 i;

    MA_ASSERT(frameCountPerIteration < ma_countof(input));

    /* Fill the input buffer with sequential numbers so we can get an idea on the state of things. Useful for inspecting the linear backend in particular. */
    for (i = 0; i < (ma_int16)ma_countof(input); i += 1) {
        input[i] = i;
    }

    for (i = 0; i < (ma_int16)ma_countof(input); i += (ma_int16)frameCountPerIteration) {
        ma_int16 output[4096];
        ma_uint64 outputFrameCount;
        ma_uint64 inputFrameCount;
        ma_uint64 requiredInputFrameCount;

        /* We retrieve the required number of input frames for the specified number of output frames, and then compare with what we actually get when reading. */
        ma_data_converter_get_required_input_frame_count(pDataConverter, frameCountPerIteration, &requiredInputFrameCount);

        outputFrameCount = frameCountPerIteration;
        inputFrameCount = ma_countof(input);
        result = ma_data_converter_process_pcm_frames(pDataConverter, input, &inputFrameCount, output, &outputFrameCount);
        if (result != MA_SUCCESS) {
            printf("Failed to process frames.");
            break;
        }

        if (inputFrameCount != requiredInputFrameCount) {
            printf("ERROR: Predicted vs actual input count mismatch: predicted=%d, actual=%d\n", (int)requiredInputFrameCount, (int)inputFrameCount);
            result = MA_ERROR;
        }
    }

    if (result != MA_SUCCESS) {
        printf("FAILED\n");
    } else {
        printf("PASSED\n");
    }

    return result;
}

ma_result test_data_converter__resampling_required_input_by_algorithm_and_rate_fixed_interval(ma_resample_algorithm algorithm, ma_uint32 rateIn, ma_uint32 rateOut, ma_uint64 frameCountPerIteration)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;
    ma_data_converter converter;

    result = init_data_converter(rateIn, rateOut, algorithm, &converter);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_required_input_fixed_interval(&converter, frameCountPerIteration);

    ma_data_converter_uninit(&converter, NULL);

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}

ma_result test_data_converter__resampling_required_input_by_algorithm_fixed_interval(ma_resample_algorithm algorithm, ma_uint64 frameCountPerIteration)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    result = test_data_converter__resampling_required_input_by_algorithm_and_rate_fixed_interval(algorithm, 44100, 48000, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_required_input_by_algorithm_and_rate_fixed_interval(algorithm, 48000, 44100, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    
    result = test_data_converter__resampling_required_input_by_algorithm_and_rate_fixed_interval(algorithm, 44100, 192000, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_required_input_by_algorithm_and_rate_fixed_interval(algorithm, 192000, 44100, frameCountPerIteration);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}

ma_result test_data_converter__resampling_required_input_by_algorithm(ma_resample_algorithm algorithm)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    result = test_data_converter__resampling_required_input_by_algorithm_fixed_interval(algorithm, 1);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_required_input_by_algorithm_fixed_interval(algorithm, 16);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_required_input_by_algorithm_fixed_interval(algorithm, 127);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }
    
    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}

ma_result test_data_converter__resampling_required_input(void)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    printf("Linear\n");
    result = test_data_converter__resampling_required_input_by_algorithm(ma_resample_algorithm_linear);
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}




/*
Nearly equal sample rates used to make the linear resampler's low-pass filter unstable. The output then
grows without bound (f32) or slams into the s16 rails from a quiet input. A normal rate pair such as
44100 -> 48000 is included so a broken resampler does not pass just by producing silence.
*/
ma_result test_linear_resampler__bounded(ma_format format, ma_uint32 order, ma_uint32 rateIn, ma_uint32 rateOut)
{
    ma_linear_resampler_config config;
    ma_linear_resampler resampler;
    float inF32[1024];
    float outF32[1024];
    ma_int16 inS16[1024];
    ma_int16 outS16[1024];
    float peakF32;
    int peakS16;
    ma_uint32 seed;
    ma_uint64 totalOut;
    ma_uint64 wantOut;
    ma_result result;

    config = ma_linear_resampler_config_init(format, 1, rateIn, rateOut);
    config.lpfOrder = order;

    result = ma_linear_resampler_init(&config, NULL, &resampler);
    if (result != MA_SUCCESS) {
        printf("ERROR: init failed for %s order %u, %u -> %u (%d)\n", (format == ma_format_f32) ? "f32" : "s16", order, rateIn, rateOut, result);
        return result;
    }

    peakF32 = 0;
    peakS16 = 0;
    seed = 1;
    totalOut = 0;
    wantOut = (ma_uint64)rateOut * 2;   /* Two seconds. The unfixed filter has already run away by then. */

    while (totalOut < wantOut) {
        ma_uint64 frameCountIn;
        ma_uint64 frameCountOut;
        ma_uint64 i;

        frameCountIn = 1024;
        frameCountOut = 1024;
        if (frameCountOut > wantOut - totalOut) {
            frameCountOut = wantOut - totalOut;
        }

        if (format == ma_format_f32) {
            for (i = 0; i < frameCountIn; i += 1) {
                seed = seed * 1664525u + 1013904223u;
                inF32[i] = ((float)(seed >> 8) / 16777216.0f * 2.0f - 1.0f) * 0.9f;
            }
            result = ma_linear_resampler_process_pcm_frames(&resampler, inF32, &frameCountIn, outF32, &frameCountOut);
        } else {
            for (i = 0; i < frameCountIn; i += 1) {
                seed = seed * 1664525u + 1013904223u;
                inS16[i] = (ma_int16)((int)((seed >> 16) % 2001u) - 1000);   /* Quiet noise, about +/- 1000. */
            }
            result = ma_linear_resampler_process_pcm_frames(&resampler, inS16, &frameCountIn, outS16, &frameCountOut);
        }

        if (result != MA_SUCCESS) {
            printf("ERROR: process failed for %s order %u, %u -> %u (%d)\n", (format == ma_format_f32) ? "f32" : "s16", order, rateIn, rateOut, result);
            ma_linear_resampler_uninit(&resampler, NULL);
            return result;
        }

        if (format == ma_format_f32) {
            for (i = 0; i < frameCountOut; i += 1) {
                float a;

                a = outF32[i];
                if (a < 0) {
                    a = -a;
                }
                if (!(a <= peakF32)) {
                    peakF32 = a;
                }
            }
        } else {
            for (i = 0; i < frameCountOut; i += 1) {
                int a;

                a = (int)outS16[i];
                if (a < 0) {
                    a = -a;
                }
                if (a > peakS16) {
                    peakS16 = a;
                }
            }
        }

        totalOut += frameCountOut;
        if (frameCountIn == 0 && frameCountOut == 0) {
            break;
        }
    }

    ma_linear_resampler_uninit(&resampler, NULL);

    if (format == ma_format_f32) {
        /* Input peaks at 0.9. A stable low-pass stays near that. The broken one reaches 1e5 and then inf. */
        if (!(peakF32 <= 4.0f)) {
            printf("ERROR: f32 peak %g for order %u, %u -> %u\n", (double)peakF32, order, rateIn, rateOut);
            return MA_ERROR;
        }
        printf("f32 order %u %u -> %u peak %g\n", order, rateIn, rateOut, (double)peakF32);
    } else {
        /* Input is +/- 1000. The broken Q14 filter rails at 32767. Normal 44100/48000 stays under 2000. */
        if (peakS16 > 8000) {
            printf("ERROR: s16 peak %d for order %u, %u -> %u\n", peakS16, order, rateIn, rateOut);
            return MA_ERROR;
        }
        printf("s16 order %u %u -> %u peak %d\n", order, rateIn, rateOut, peakS16);
    }

    return MA_SUCCESS;
}

ma_result test_linear_resampler__near_equal_rates_stay_bounded(void)
{
    static const ma_uint32 orders[3] = {2, 4, 8};
    static const ma_uint32 pairs[8][2] = {
        {48002, 48000},
        {47999, 48000},
        {48000, 48002},
        {48001, 48000},
        {8000,  8001},
        {192000, 191999},
        {44100, 48000},
        {48000, 44100}
    };
    ma_uint32 iOrder;
    ma_uint32 iPair;
    ma_bool32 hasError;

    hasError = MA_FALSE;
    printf("Near-equal rates\n");

    for (iOrder = 0; iOrder < ma_countof(orders); iOrder += 1) {
        for (iPair = 0; iPair < ma_countof(pairs); iPair += 1) {
            if (test_linear_resampler__bounded(ma_format_f32, orders[iOrder], pairs[iPair][0], pairs[iPair][1]) != MA_SUCCESS) {
                hasError = MA_TRUE;
            }
            if (test_linear_resampler__bounded(ma_format_s16, orders[iOrder], pairs[iPair][0], pairs[iPair][1]) != MA_SUCCESS) {
                hasError = MA_TRUE;
            }
        }
    }

    if (hasError) {
        printf("FAILED\n");
        return MA_ERROR;
    }

    printf("PASSED\n");
    return MA_SUCCESS;
}


ma_result test_data_converter__resampling(void)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    result = test_data_converter__resampling_expected_output();
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling_required_input();
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    if (hasError) {
        return MA_ERROR;
    } else {
        return MA_SUCCESS;
    }
}


int test_entry__data_converter(int argc, char** argv)
{
    ma_result result;
    ma_bool32 hasError = MA_FALSE;

    (void)argc;
    (void)argv;

#if 0
    result = test_data_converter__passthrough();
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }
#endif

    result = test_linear_resampler__near_equal_rates_stay_bounded();
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }

    result = test_data_converter__resampling();
    if (result != MA_SUCCESS) {
        hasError = MA_TRUE;
    }


    if (hasError) {
        return -1;
    } else {
        return 0;
    }
}



int main(int argc, char** argv)
{
    ma_register_test("Data Conversion", test_entry__data_converter);

    return ma_run_tests(argc, argv);
}
