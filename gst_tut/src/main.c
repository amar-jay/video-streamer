#include <gst/gst.h>
#include <stdio.h>

int example_1() {
  GstElement *pipeline;
  GstBus *bus;
  GstMessage *msg;
  printf("This example creates a simple GStreamer pipeline that plays a test "
         "video pattern.\n");

  // Create a simple pipeline that plays a test video pattern
  pipeline = gst_parse_launch("videotestsrc ! autovideosink", NULL);

  // Start playing the pipeline
  gst_element_set_state(pipeline, GST_STATE_PLAYING);
  printf("Playing video test pattern...\n");

  // Wait until error or EOS
  bus = gst_element_get_bus(pipeline);
  msg = gst_bus_timed_pop_filtered(bus, GST_CLOCK_TIME_NONE,
                                   GST_MESSAGE_ERROR | GST_MESSAGE_EOS);

  // Free resources
  if (msg != NULL)
    gst_message_unref(msg);
  gst_object_unref(bus);
  gst_element_set_state(pipeline, GST_STATE_NULL);
  gst_object_unref(pipeline);
  return 0;
}

int example_2() {
  GstElement *pipeline;
  GstBus *bus;
  GstMessage *msg;

  printf("This example creates a simple GStreamer pipeline that plays a "
         "remote video file.\n");
  pipeline = gst_parse_launch("playbin "
                              "uri=https://gstreamer.freedesktop.org/data/"
                              "media/sintel_trailer-480p.webm",
                              NULL);

  gst_element_set_state(pipeline, GST_STATE_PLAYING);
  printf("Playing video test pattern...\n");

  // Wait until error or EOS
  bus = gst_element_get_bus(pipeline);
  msg = gst_bus_timed_pop_filtered(bus, GST_CLOCK_TIME_NONE,
                                   GST_MESSAGE_ERROR | GST_MESSAGE_EOS);

  // Free resources
  if (msg != NULL)
    gst_message_unref(msg);
  gst_object_unref(bus);
  gst_element_set_state(pipeline, GST_STATE_NULL);
  gst_object_unref(pipeline);
  return 0;
}

int example_3() {
  GstElement *pipeline, *source, *sink;
  GstBus *bus;
  GstMessage *msg;
  GstStateChangeReturn ret;

  /* Create the elements */
  source = gst_element_factory_make("videotestsrc", "source");
  sink = gst_element_factory_make("autovideosink", "sink");

  /* Create the empty pipeline */
  pipeline = gst_pipeline_new("test-pipeline");

  if (!pipeline || !source || !sink) {
    g_printerr("Not all elements could be created.\n");
    return -1;
  }

  /* Build the pipeline */
  gst_bin_add_many(GST_BIN(pipeline), source, sink, NULL);
  if (gst_element_link(source, sink) != TRUE) {
    g_printerr("Elements could not be linked.\n");
    gst_object_unref(pipeline);
    return -1;
  }

  /* Modify the source's properties */
  g_object_set(source, "pattern", 0, NULL);

  /* Start playing */
  ret = gst_element_set_state(pipeline, GST_STATE_PLAYING);
  if (ret == GST_STATE_CHANGE_FAILURE) {
    g_printerr("Unable to set the pipeline to the playing state.\n");
    gst_object_unref(pipeline);
    return -1;
  }

  /* Wait until error or EOS */
  bus = gst_element_get_bus(pipeline);
  msg = gst_bus_timed_pop_filtered(bus, GST_CLOCK_TIME_NONE,
                                   GST_MESSAGE_ERROR | GST_MESSAGE_EOS);

  /* Parse message */
  if (msg != NULL) {
    GError *err;
    gchar *debug_info;

    switch (GST_MESSAGE_TYPE(msg)) {
    case GST_MESSAGE_ERROR:
      gst_message_parse_error(msg, &err, &debug_info);
      g_printerr("Error received from element %s: %s\n",
                 GST_OBJECT_NAME(msg->src), err->message);
      g_printerr("Debugging information: %s\n",
                 debug_info ? debug_info : "none");
      g_clear_error(&err);
      g_free(debug_info);
      break;
    case GST_MESSAGE_EOS:
      g_print("End-Of-Stream reached.\n");
      break;
    default:
      /* We should not reach here because we only asked for ERRORs and EOS */
      g_printerr("Unexpected message received.\n");
      break;
    }
    gst_message_unref(msg);
  }

  /* Free resources */
  gst_object_unref(bus);
  gst_element_set_state(pipeline, GST_STATE_NULL);
  gst_object_unref(pipeline);
  return 0;
}

int examples(int argc, char *argv[]) {
  // which example from input
  int example_number = 1;
  printf("Enter example number: ");
  scanf("%d", &example_number);

  switch (example_number) {
  case 1:
    example_1();
    break;
  case 2:
    example_2();
    break;
  case 3:
    example_3();
    break;
  default:
    printf("Example %d not found.\n", example_number);
    break;
  }
  return 0;
}
int main(int argc, char *argv[]) {
  guint major, minor, micro, nano;

  gst_init(&argc, &argv);

  gst_version(&major, &minor, &micro, &nano);
  printf("GStreamer version: %u.%u.%u.%u\n", major, minor, micro, nano);

  // simple pipeline example
#if defined(__APPLE__) && TARGET_OS_MAC && !TARGET_OS_IPHONE
  return gst_macos_main((GstMainFunc)examples, argc, argv, NULL);
#else
  return examples(argc, argv);
#endif
  return 0;
}
